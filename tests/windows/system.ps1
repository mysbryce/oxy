# What an app asks of the system besides dialogs and notifications, in both front ends.
# These use the clipboard, the browser, the registry and the real keyboard, so they run only on a computer that nobody uses.
if (-not $env:CI) { Write-Host 'skip  the clipboard, links, shortcuts and settings: they need a computer that nobody uses'; return }

Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type -Namespace Keys -Name Api -MemberDefinition '[DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra); [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr window, int how); [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr window); [DllImport("user32.dll")] public static extern IntPtr GetShellWindow(); [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow(); [DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr SendMessageTimeout(IntPtr window, uint message, UIntPtr w, string l, uint how, uint wait, out UIntPtr answer);'

# Ctrl, Shift and F9, while the desktop is in front and not the app.
function Push-Shortcut {
    $null = [Keys.Api]::SetForegroundWindow([Keys.Api]::GetShellWindow())
    Start-Sleep -Milliseconds 300
    if ([Keys.Api]::GetForegroundWindow() -eq $app.MainWindowHandle) { throw 'the app is still in front' }
    foreach ($key in 0x11, 0x10, 0x78) { [Keys.Api]::keybd_event($key, 0, 0, [UIntPtr]::Zero) }
    foreach ($key in 0x78, 0x10, 0x11) { [Keys.Api]::keybd_event($key, 0, 2, [UIntPtr]::Zero) }
}

# Makes the programs of this computer light (1) or dark (0), as its settings do.
$theme = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize'
function Set-Theme($light) {
    Set-ItemProperty $theme AppsUseLightTheme $light -Type DWord
    $answer = [UIntPtr]::Zero
    $null = [Keys.Api]::SendMessageTimeout([IntPtr]0xffff, 0x1a, [UIntPtr]::Zero, 'ImmersiveColorSet', 2, 1000, [ref]$answer) # WM_SETTINGCHANGE to every window
}

# How many dots in the taskbar are red, as the circle with a number, or green, as the progress.
function Get-Colors {
    $bar = [Windows.Forms.Screen]::PrimaryScreen; $height = $bar.Bounds.Height - $bar.WorkingArea.Height
    $picture = New-Object Drawing.Bitmap $bar.Bounds.Width, $height
    [Drawing.Graphics]::FromImage($picture).CopyFromScreen(0, $bar.WorkingArea.Height, 0, 0, $picture.Size)
    $red = 0; $green = 0
    for ($x = 0; $x -lt [Math]::Min(1200, $picture.Width); $x++) {
        for ($y = 0; $y -lt $height; $y++) {
            $dot = $picture.GetPixel($x, $y)
            if ($dot.R -gt 170 -and $dot.G -lt 80 -and $dot.B -lt 80) { $red++ } elseif ($dot.G -gt $dot.R + 50 -and $dot.G -gt $dot.B + 50) { $green++ }
        }
    }
    @{ Red = $red; Green = $green }
}

foreach ($exe in (Build-App desktop.native.main), (Build-App desktop.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]
    $data = "$env:LOCALAPPDATA\oxy-desktop-example"
    $run = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run'

    Test "a shortcut works while another program is in front, and the app remembers it ($kind)" {
        Remove-Item "$data\settings.json", "$data\app.log" -ErrorAction SilentlyContinue
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Shortcut; Wait-Text 'Pressed: 1'
        Push-Shortcut; Wait-Text 'Pressed: 2'
        # A second one, as under `oxy dev`, cannot have the same keys.
        $first = $app; $env:OXY_DEV = '1'
        try { Open-App $exe; Wait-Text 'The system refused: Error.ShortcutTaken'; Close-App } finally { $env:OXY_DEV = $null; $script:app = $first }
        Close-App
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Shortcut; Wait-Text 'Pressed: 3'
        Close-App
        $log = @(Get-Content "$data\app.log")
        if ($log.Count -ne 3 -or $log[0] -notmatch '^\d{4}-\d\d-\d\d \d\d:\d\d:\d\d The app started\.$') { throw "the log has: $($log -join ' / ')" }
    }

    Test "the taskbar shows progress and a number ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        $before = Get-Colors
        foreach ($done in 1, 2, 3) { Push-Button Work; Wait-Text "Work: $done of 4" }
        $null = Wait-For 'a red circle and a green bar' { $now = Get-Colors; $now.Red -gt $before.Red + 40 -and $now.Green -gt $before.Green + 40 } 10
        # The button in the taskbar is a new one after this, and Windows forgets what the old one had.
        $window = $app.MainWindowHandle
        $null = [Keys.Api]::ShowWindow($window, 0); Start-Sleep -Milliseconds 700
        $null = Wait-For 'the button to go' { (Get-Colors).Red -le $before.Red + 10 } 10
        $null = [Keys.Api]::ShowWindow($window, 5)
        $null = Wait-For 'the circle to come back' { (Get-Colors).Red -gt $before.Red + 40 } 10
        foreach ($done in 4, 0) { Push-Button Work; Wait-Text "Work: $done of 4" }
        $null = Wait-For 'an empty button' { $now = Get-Colors; $now.Red -le $before.Red + 10 -and $now.Green -le $before.Green + 10 } 10
        Close-App
    }

    Test "an open window becomes light and dark with the computer ($kind)" {
        $before = (Get-ItemProperty $theme -ErrorAction SilentlyContinue).AppsUseLightTheme
        try {
            Set-Theme 0
            Open-App $exe; Wait-Text 'Nothing yet.'
            foreach ($light in 0, 1, 0) {
                Set-Theme $light
                $null = Wait-For "a window with the theme $light" { ((Get-Brightness $app.MainWindowHandle) -gt 0.5) -eq [bool]$light } 10
            }
            Close-App
        } finally {
            if ($null -eq $before) { Remove-ItemProperty $theme AppsUseLightTheme } else { Set-Theme $before }
        }
    }

    Test "text goes to the clipboard and comes back ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Copy; Wait-Text 'Copied.'
        if ((Get-Clipboard -Raw) -ne 'Hello from Oxy') { throw "the clipboard has '$(Get-Clipboard -Raw)'" }
        $word = "caf$([char]0xE9)"
        Set-Clipboard $word
        Push-Button Paste; Wait-Text "Pasted: $word"
        [Windows.Forms.Clipboard]::Clear()
        Push-Button Paste
        $null = Wait-For 'an empty paste' { $all = (Find-All ([Windows.Automation.ControlType]::Text) | ForEach-Object { $_.Current.Name }) -join ''; $all -match 'Pasted:' -and $all -notmatch $word }
        Close-App
    }

    Test "the app can start with the computer ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Autostart; Wait-Text 'Starts with the computer.'
        $command = (Get-ItemProperty $run).'oxy-desktop-example'
        if ($command -ne "`"$exe`"") { throw "Windows would start $command" }
        Push-Button Autostart; Wait-Text 'Does not start with the computer.'
        if ((Get-ItemProperty $run).'oxy-desktop-example') { throw 'it still starts' }
        Close-App
    }

    Test "a token stays encrypted until the app deletes it ($kind)" {
        Remove-Item "$data\secret-token.bin" -ErrorAction SilentlyContinue
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Look; Wait-Text 'There is no token.'
        Push-Button Keep; Wait-Text 'The token is safe.'
        Close-App
        if ([Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes("$data\secret-token.bin")) -match 'abc-123') { throw 'the file shows the token' }
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Look; Wait-Text 'The token has 7 letters.'
        Push-Button Forget; Wait-Text 'The token is gone.'
        Push-Button Look; Wait-Text 'There is no token.'
        Close-App
    }

    Test "a link opens in the browser, and a folder in the file manager ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Link; Wait-Text 'The browser has it.'
        $browser = Wait-For 'the browser' { Get-CimInstance Win32_Process | Where-Object { $_.CommandLine -match 'blood-lang\.org/\?from=oxy' } }
        $browser | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }
        # Windows would rather run a program with the folder's name.
        Set-Content "$repo\examples.bat" "echo > `"$temp\ran.txt`""
        Push-Button Show; Wait-Text 'The folder is open.'
        $shell = New-Object -ComObject Shell.Application
        (Wait-For 'the folder' { $shell.Windows() | Where-Object { $_.LocationURL -like '*/examples' } }) | ForEach-Object { $_.Quit() }
        Remove-Item "$repo\examples.bat"
        if (Test-Path "$temp\ran.txt") { throw 'it ran examples.bat instead' }
        Push-Button Reveal; Wait-Text 'The file is selected.'
        $folder = Wait-For 'the folder of the file' { $shell.Windows() | Where-Object { $_.LocationURL -like '*/desktop/webview/page' } }
        $null = Wait-For 'the file to be selected' { @($folder.Document.SelectedItems() | ForEach-Object Name) -like 'index*' }
        $folder | ForEach-Object { $_.Quit() }
        Close-App
    }
}
