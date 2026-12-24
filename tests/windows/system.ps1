# What an app asks of the system besides dialogs and notifications, in both front ends.
# These use the clipboard, the browser, the registry and the real keyboard, so they run only on a computer that nobody uses.
if (-not $env:CI) { Write-Host 'skip  the clipboard, links, shortcuts and settings: they need a computer that nobody uses'; return }

Add-Type -AssemblyName System.Windows.Forms
Add-Type -Namespace Keys -Name Api -MemberDefinition '[DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra); [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr window); [DllImport("user32.dll")] public static extern IntPtr GetShellWindow(); [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();'

# Ctrl, Shift and F9, while the desktop is in front and not the app.
function Push-Shortcut {
    $null = [Keys.Api]::SetForegroundWindow([Keys.Api]::GetShellWindow())
    Start-Sleep -Milliseconds 300
    if ([Keys.Api]::GetForegroundWindow() -eq $app.MainWindowHandle) { throw 'the app is still in front' }
    foreach ($key in 0x11, 0x10, 0x78) { [Keys.Api]::keybd_event($key, 0, 0, [UIntPtr]::Zero) }
    foreach ($key in 0x78, 0x10, 0x11) { [Keys.Api]::keybd_event($key, 0, 2, [UIntPtr]::Zero) }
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
        Close-App
    }
}
