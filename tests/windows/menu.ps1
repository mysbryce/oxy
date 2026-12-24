# The menu bar, the menu at the mouse and the tray icon, in both front ends.
# The tray needs the real mouse, so these run only on a computer that nobody uses.
if (-not $env:CI) { Write-Host 'skip  menus and the tray: they need a computer that nobody uses'; return }

# UI Automation does not see these menus, so this asks Windows for each line's place and clicks there.
Add-Type -Namespace Menu -Name Api -UsingNamespace System.Text -MemberDefinition @'
[StructLayout(LayoutKind.Sequential)] public struct Icon { public int Size; public IntPtr Window; public int Id; public Guid Guid; }
[StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; }
[DllImport("shell32.dll")] public static extern int Shell_NotifyIconGetRect(ref Icon icon, out Rect place);
[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern IntPtr FindWindowExW(IntPtr parent, IntPtr after, string kind, string title);
[DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr window);
[DllImport("user32.dll")] public static extern bool IsIconic(IntPtr window);
[DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr window, int how);
[DllImport("user32.dll")] public static extern IntPtr SendMessageW(IntPtr window, uint message, IntPtr w, IntPtr l);
[DllImport("user32.dll")] public static extern bool PostMessageW(IntPtr window, uint message, IntPtr w, IntPtr l);
[DllImport("user32.dll")] public static extern IntPtr GetMenu(IntPtr window);
[DllImport("user32.dll")] public static extern int GetMenuItemCount(IntPtr menu);
[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern int GetMenuStringW(IntPtr menu, uint item, StringBuilder text, int room, uint flags);
[DllImport("user32.dll")] public static extern uint GetMenuState(IntPtr menu, uint item, uint flags);
[DllImport("user32.dll")] public static extern bool GetMenuItemRect(IntPtr window, IntPtr menu, uint item, out Rect place);
[DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
[DllImport("user32.dll")] public static extern void mouse_event(uint flags, int x, int y, uint data, UIntPtr extra);
'@

# The lines of a menu, with their state: 1 or 2 is grey, 8 has a check mark.
function Read-Menu($window, $menu) {
    for ($i = 0; $i -lt [Menu.Api]::GetMenuItemCount($menu); $i++) {
        $text = New-Object Text.StringBuilder 100
        $null = [Menu.Api]::GetMenuStringW($menu, $i, $text, 100, 0x400)
        @{ Name = $text.ToString(); State = [Menu.Api]::GetMenuState($menu, $i, 0x400) -band 0xFF; Window = $window; Menu = $menu; Index = $i }
    }
}

# An open menu is a window with the class #32768, and MN_GETHMENU asks it for its menu.
function Find-Line($name) {
    $script:lines = @()
    $window = [IntPtr]::Zero
    while (($window = [Menu.Api]::FindWindowExW([IntPtr]::Zero, $window, '#32768', $null)) -ne [IntPtr]::Zero) {
        if ([Menu.Api]::IsWindowVisible($window)) { $script:lines += Read-Menu $window ([Menu.Api]::SendMessageW($window, 0x1E1, [IntPtr]::Zero, [IntPtr]::Zero)) }
    }
    $lines | Where-Object { $_.Name -eq $name } | Select-Object -First 1
}

function Click-Line($line) {
    $place = New-Object Menu.Api+Rect
    if (-not [Menu.Api]::GetMenuItemRect($line.Window, $line.Menu, $line.Index, [ref]$place)) { throw "'$($line.Name)' has no place on the screen" }
    $null = [Menu.Api]::SetCursorPos(($place.Left + $place.Right) / 2, ($place.Top + $place.Bottom) / 2)
    Start-Sleep -Milliseconds 300
    foreach ($flag in 2, 4) { [Menu.Api]::mouse_event($flag, 0, 0, 0, [UIntPtr]::Zero) }
    Start-Sleep -Milliseconds 300
}

function Wait-Line($name) {
    try { Wait-For "'$name' in a menu" { Find-Line $name } 10 } catch { throw "$_, but the menus have: $(($lines | ForEach-Object { $_.Name }) -join ', ')" }
}

function Push-Line($name) { Click-Line (Wait-Line $name) }

function Open-Bar {
    $menu = Wait-For 'the menu bar' { $m = [Menu.Api]::GetMenu($app.MainWindowHandle); if ($m -ne [IntPtr]::Zero) { $m } } 10
    Click-Line @(Read-Menu $app.MainWindowHandle $menu)[0]
}

# Windows can keep a new icon behind an arrow, so this checks that Windows has the icon, and then sends its click.
function Push-Icon($what = 0x400) {
    $window = [Menu.Api]::FindWindowExW([IntPtr]::Zero, [IntPtr]::Zero, 'OxyTray', $null)
    $icon = New-Object Menu.Api+Icon
    $icon.Size = [Runtime.InteropServices.Marshal]::SizeOf($icon); $icon.Window = $window; $icon.Id = 1
    $place = New-Object Menu.Api+Rect
    $code = [Menu.Api]::Shell_NotifyIconGetRect([ref]$icon, [ref]$place)
    if ($code -lt 0) { throw "Windows has no such icon: $code" }
    $null = [Menu.Api]::PostMessageW($window, 0x8000, [IntPtr](300 -shl 16 -bor 300), [IntPtr](1 -shl 16 -bor $what))
}

function Wait-End { if (-not $app.WaitForExit(10000)) { throw 'the app is still open' }; if ($app.ExitCode) { throw "exit code $($app.ExitCode)" } }

function Wait-Shown { $null = Wait-For 'the window to come back' { [Menu.Api]::IsWindowVisible($window) } }

# Closes the window, as its button does.
function Hide-Window {
    $null = [Menu.Api]::PostMessageW($window, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
    $null = Wait-For 'the window to hide' { -not [Menu.Api]::IsWindowVisible($window) }
    if ($app.HasExited) { throw 'the app ended' }
}

function Open-InTray($exe) {
    Open-App $exe; Wait-Text 'Nothing yet.'
    $script:window = $app.MainWindowHandle
    Push-Button Tray; Wait-Text 'The tray has an icon.'
    Hide-Window
}

foreach ($exe in (Build-App desktop.native.main), (Build-App desktop.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]

    Test "a menu bar sends messages ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Bar; Wait-Text 'The window has a menu bar.'
        Open-Bar; Push-Line Wave; Wait-Text 'Somebody waved.'
        Open-Bar; Push-Line Loud; Wait-Text 'It is loud.'
        Open-Bar
        if (-not ((Wait-Line Loud).State -band 8)) { throw 'Loud has no check mark' }
        if (-not ((Wait-Line Later).State -band 3)) { throw 'Later is not grey' }
        Push-Line Loud; Wait-Text 'It is quiet.'
        Open-Bar; Push-Line More; Push-Line Leave
        Wait-End
    }

    Test "a menu opens at the mouse ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Menu; Push-Line Wave; Wait-Text 'Somebody waved.'
        Push-Button Menu; Push-Line More; Push-Line Leave
        Wait-End
    }

    Test "an icon in the tray has a menu ($kind)" {
        Open-App $exe; Wait-Text 'Nothing yet.'
        Push-Button Tray; Wait-Text 'The tray has an icon.'
        Push-Icon; Push-Line Wave; Wait-Text 'Somebody waved.'
        Push-Icon; Push-Line More; Push-Line Leave
        Wait-End
    }

    Test "closing the window leaves the app in the tray ($kind)" {
        Open-InTray $exe
        Push-Icon; Wait-Shown
        Hide-Window
        Push-Icon 0x7B; Push-Line Window; Wait-Shown; Wait-Text 'Here again.'
        Hide-Window
        $again = Start-Process $exe -WorkingDirectory $repo -NoNewWindow -PassThru
        if (-not $again.WaitForExit(10000)) { $again.Kill(); throw 'the second start kept running' }
        Wait-Shown
        $null = [Menu.Api]::ShowWindow($window, 6) # minimized
        Hide-Window
        Push-Icon; Wait-Shown
        if ([Menu.Api]::IsIconic($window)) { throw 'the window is still minimized' }
        Hide-Window
        Push-Icon 0x7B; Push-Line More; Push-Line Leave
        Wait-End
    }

    Test "a window in the tray can copy, comes back without its icon, and ends with Windows ($kind)" {
        Open-InTray $exe
        Set-Clipboard 'before'
        Push-Icon 0x7B; Push-Line More; Push-Line Copy
        $null = Wait-For 'the text on the clipboard' { (Get-Clipboard -Raw) -notmatch 'before' }
        Push-Icon 0x7B; Push-Line More; Push-Line 'No icon'; Wait-Shown; Wait-Text 'The icon has gone.'
        Push-Button Tray; Wait-Text 'The tray has an icon.'
        Hide-Window
        $null = [Menu.Api]::SendMessageW($window, 0x16, [IntPtr]1, [IntPtr]::Zero) # Windows says that it ends the app
        $null = [Menu.Api]::PostMessageW($window, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
        Wait-End
    }
}
