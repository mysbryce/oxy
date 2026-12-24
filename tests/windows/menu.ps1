# The menu bar, the menu at the mouse and the tray icon, in both front ends.
# The tray needs the real mouse, so these run only on a computer that nobody uses.
if (-not $env:CI) { Write-Host 'skip  menus and the tray: they need a computer that nobody uses'; return }

Add-Type -Namespace Tray -Name Api -MemberDefinition @'
[StructLayout(LayoutKind.Sequential)] public struct Icon { public int Size; public IntPtr Window; public int Id; public Guid Guid; }
[StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; }
[DllImport("shell32.dll")] public static extern int Shell_NotifyIconGetRect(ref Icon icon, out Rect place);
[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr FindWindowW(string kind, string title);
[DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
[DllImport("user32.dll")] public static extern void mouse_event(uint flags, int x, int y, uint data, UIntPtr extra);
'@

function Find-Line($from, $name) {
    $kind = [Windows.Automation.AutomationElement]
    $all = New-Object Windows.Automation.AndCondition (New-Object Windows.Automation.PropertyCondition $kind::ControlTypeProperty, ([Windows.Automation.ControlType]::MenuItem)), (New-Object Windows.Automation.PropertyCondition $kind::NameProperty, $name)
    $from.FindFirst('Descendants', $all)
}

# An open menu is a window of its own, with the class #32768.
function Find-Open($name) {
    $kind = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::ClassNameProperty), '#32768'
    foreach ($menu in [Windows.Automation.AutomationElement]::RootElement.FindAll('Subtree', $kind)) { $line = Find-Line $menu $name; if ($line) { return $line } }
}

function Open-Line($line) { $line.GetCurrentPattern([Windows.Automation.ExpandCollapsePattern]::Pattern).Expand() }
function Push-Line($name) { (Wait-For "'$name' in a menu" { Find-Open $name }).GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke() }
function Open-Bar { Open-Line (Wait-For 'the menu bar' { Find-Line ([Windows.Automation.AutomationElement]::FromHandle($app.MainWindowHandle)) 'Actions' }) }

function Find-Icon {
    $icon = New-Object Tray.Api+Icon
    $icon.Size = [Runtime.InteropServices.Marshal]::SizeOf($icon)
    $icon.Window = [Tray.Api]::FindWindowW('OxyTray', $null)
    $icon.Id = 1
    $place = New-Object Tray.Api+Rect
    if ($icon.Window -ne 0 -and [Tray.Api]::Shell_NotifyIconGetRect([ref]$icon, [ref]$place) -ge 0) { $place }
}

# Windows can keep a new icon behind an arrow. It then gives the place of the arrow, and the first click shows the icon.
function Push-Icon {
    foreach ($try in 1..3) {
        $place = Wait-For 'the icon' { Find-Icon }
        $null = [Tray.Api]::SetCursorPos(($place.Left + $place.Right) / 2, ($place.Top + $place.Bottom) / 2)
        Start-Sleep -Milliseconds 300
        foreach ($flag in 2, 4) { [Tray.Api]::mouse_event($flag, 0, 0, 0, [UIntPtr]::Zero) }
        try { $null = Wait-For 'the menu' { Find-Open 'Wave' } 3; return } catch { }
    }
    throw "the icon at $($place.Left), $($place.Top) opened no menu"
}

function Wait-End { if (-not $app.WaitForExit(10000)) { throw 'the app is still open' }; if ($app.ExitCode) { throw "exit code $($app.ExitCode)" } }

foreach ($exe in (Build-App desktop.native.main), (Build-App desktop.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]

    Test "a menu bar sends messages ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Bar; Wait-Text 'The window has a menu bar.'
        Open-Bar; Push-Line Wave; Wait-Text 'Somebody waved.'
        Open-Bar; Push-Line Loud; Wait-Text 'It is loud.'
        Open-Bar
        $line = Wait-For 'Loud' { Find-Open Loud }
        if ($line.GetCurrentPattern([Windows.Automation.TogglePattern]::Pattern).Current.ToggleState -ne 'On') { throw 'Loud has no check mark' }
        if ((Find-Open Later).Current.IsEnabled) { throw 'Later is not grey' }
        Push-Line Loud; Wait-Text 'It is quiet.'
        Open-Bar; Open-Line (Wait-For 'More' { Find-Open More }); Push-Line Leave
        Wait-End
    }

    Test "a menu opens at the mouse ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Menu; Push-Line Wave; Wait-Text 'Somebody waved.'
        Push-Button Menu; Open-Line (Wait-For 'More' { Find-Open More }); Push-Line Leave
        Wait-End
    }

    Test "an icon in the tray has a menu ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Tray; Wait-Text 'The tray has an icon.'
        Push-Icon; Push-Line Wave; Wait-Text 'Somebody waved.'
        Push-Icon; Open-Line (Wait-For 'More' { Find-Open More }); Push-Line Leave
        Wait-End
    }
}
