# An app with more than one window, in both front ends. The tests next to `examples/windows` do what a person does in them.
Add-Type -Namespace Several -Name Api -MemberDefinition '[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr FindWindow(IntPtr kind, string title); [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l); [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr window); [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr window); [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr window, int how); [DllImport("user32.dll")] public static extern bool MoveWindow(IntPtr window, int x, int y, int width, int height, bool paint); [StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; } [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr window, out Rect r);'

function Open-Settings {
    Push-Button Settings
    Wait-For 'the settings window' { $w = [Several.Api]::FindWindow([IntPtr]::Zero, 'Settings'); if ([Several.Api]::IsWindowVisible($w)) { $w } }
}
function Get-Place($window) {
    $r = New-Object Several.Api+Rect
    $null = [Several.Api]::GetWindowRect($window, [ref]$r)
    "$($r.Left) $($r.Top) $($r.Right) $($r.Bottom)"
}

foreach ($exe in (Build-App windows.native.main), (Build-App windows.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]

    Test "a second window closes alone, comes back where it was, and ends with the app ($kind)" {
        Remove-Item "$env:LOCALAPPDATA\oxy-windows-example\window-settings.ini" -ErrorAction SilentlyContinue
        Open-App $exe; Wait-Text 'Hello, Ann!'
        $settings = Open-Settings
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
}
