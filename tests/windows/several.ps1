# An app with more than one window, in both front ends. The tests next to `examples/windows` do what a person does in them.
Add-Type -Namespace Several -Name Api -MemberDefinition '[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr FindWindow(IntPtr kind, string title); [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l); [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr window); [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr window); [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr window, int how); [DllImport("user32.dll")] public static extern bool MoveWindow(IntPtr window, int x, int y, int width, int height, bool paint); [StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; } [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr window, out Rect r); [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr window, out Rect r);'

function Open-Settings {
    Push-Button Settings
    Wait-For 'the settings window' { $w = [Several.Api]::FindWindow([IntPtr]::Zero, 'Settings'); if ([Several.Api]::IsWindowVisible($w)) { $w } }
}
function Get-Place($window) {
    $r = New-Object Several.Api+Rect
    $null = [Several.Api]::GetWindowRect($window, [ref]$r)
    "$($r.Left) $($r.Top) $($r.Right) $($r.Bottom)"
}

function Find-In($window, $text) {
    $name = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::NameProperty), $text
    Wait-For "the button '$text'" { [Windows.Automation.AutomationElement]::FromHandle($window).FindFirst('Descendants', $name) }
}

foreach ($exe in (Build-App windows.native.main), (Build-App windows.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]

    Test "a second window closes alone, comes back where it was, and ends with the app ($kind)" {
        Remove-Item "$env:LOCALAPPDATA\oxy-windows-example\window-settings.ini" -ErrorAction SilentlyContinue
        Open-App $exe; Wait-Text 'Hello, Ann!'
        $settings = Open-Settings
        # Only the settings have a smallest size.
        $width = @{}
        foreach ($window in $settings, $app.MainWindowHandle) {
            $null = [Several.Api]::MoveWindow($window, 140, 110, 100, 100, $true)
            $r = New-Object Several.Api+Rect
            $null = [Several.Api]::GetClientRect($window, [ref]$r)
            $width[$window] = $r.Right
        }
        if ($width[$settings] -lt 300 -or $width[$app.MainWindowHandle] -ge 300) { throw "the smallest settings are $($width[$settings]) wide, and the first window $($width[$app.MainWindowHandle])" }
        $null = [Several.Api]::MoveWindow($app.MainWindowHandle, 140, 110, 420, 330, $true)
        $null = [Several.Api]::MoveWindow($settings, 140, 110, 420, 330, $true)
        $want = Get-Place $settings
        $null = [Several.Api]::PostMessage($settings, 0x10, [IntPtr]::Zero, [IntPtr]::Zero) # WM_CLOSE, as the X does
        $null = Wait-For 'the settings window to close' { [Several.Api]::FindWindow([IntPtr]::Zero, 'Settings') -eq [IntPtr]::Zero }
        Wait-Text 'Hello, Ann!'

        $settings = Open-Settings
        $got = Get-Place $settings
        if ($got -ne $want) { throw "it was at $want, and came back at $got" }
        $null = [Several.Api]::ShowWindow($settings, 6) # minimized
        $null = Wait-For 'the settings window to go away' { [Several.Api]::IsIconic($settings) }
        Push-Button Settings
        $null = Wait-For 'the same window to come back' { -not [Several.Api]::IsIconic($settings) }
        Close-App
    }

    Test "an app is light or dark, as somebody chooses in its settings ($kind)" {
        Open-App $exe; Wait-Text 'Hello, Ann!'
        $main = $app.MainWindowHandle; $settings = Open-Settings
        foreach ($choice in 'Light', 'Dark', 'Light') {
            $button = Find-In $settings $choice
            Start-Sleep -Milliseconds 500
            $button.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
            foreach ($window in $main, $settings) {
                $null = Wait-For "a window that is $choice, and it is $(Get-Brightness $window)" { ((Get-Brightness $window) -gt 0.5) -eq ($choice -eq 'Light') } 10
            }
        }
    }

    Test "everything in both windows gets larger, and small again ($kind)" {
        Open-App $exe; Wait-Text 'Hello, Ann!'
        $main = $app.MainWindowHandle; $settings = Open-Settings
        $before = @{}
        foreach ($window in $main, $settings) { $before[$window] = (Find-In $window $(if ($window -eq $main) { 'Settings' } else { 'Done' })).Current.BoundingRectangle.Width }
        foreach ($choice in @('125%', 1.25), @('100%', 1.0)) {
            $button = Find-In $settings $choice[0]
            Start-Sleep -Milliseconds 500
            $button.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
            foreach ($window in $main, $settings) {
                $text = if ($window -eq $main) { 'Settings' } else { 'Done' }
                $null = Wait-For "a button that is $($choice[1]) times as wide" { [Math]::Abs((Find-In $window $text).Current.BoundingRectangle.Width / $before[$window] - $choice[1]) -lt 0.06 } 10
            }
            if ($choice[1] -eq 1.0) { continue }
            # A window that opens later is as large as the others.
            $null = [Several.Api]::PostMessage($settings, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
            $null = Wait-For 'the settings window to close' { [Several.Api]::FindWindow([IntPtr]::Zero, 'Settings') -eq [IntPtr]::Zero }
            $width = $before[$settings]; $settings = Open-Settings; $before[$settings] = $width
            $null = Wait-For 'a new window with the same zoom' { [Math]::Abs((Find-In $settings 'Done').Current.BoundingRectangle.Width / $width - 1.25) -lt 0.06 } 10
        }
        Close-App
    }
}
