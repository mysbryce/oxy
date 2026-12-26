# The native components.

$parts = Build-App native.main

Test 'every native component works' {
    Open-App $parts
    Wait-Text 'The list is empty.'
    Send-Text 'Your name' 'Ann'; Wait-Text 'Hello, Ann!'
    Push-Button 'Add to list'
    $null = Wait-For "'Ann' in the list" { (Find-All ([Windows.Automation.ControlType]::Text) | ForEach-Object { $_.Current.Name }) -contains 'Ann' }
    Switch-Box 'Save on exit'
    Switch-Box 'Dark mode'
    Push-Button Clear; Wait-Text 'The list is empty.'
    Close-App
}

Test 'messages from a thread wake a window that nobody touches' {
    Open-App (Build-App threads.main)
    Start-Sleep 6 # looking at the window would wake it too
    Wait-Text 'All in time'
    Close-App
}

$gallery = Build-App components.main
Add-Type -Namespace Native -Name Api -MemberDefinition '[DllImport("user32.dll")] public static extern bool PostMessageW(IntPtr window, uint message, IntPtr key, IntPtr more);'

# These go to the app itself, so it does not have to be in front.
function Send-Keys([int[]]$keys) { foreach ($key in $keys) { foreach ($message in 0x100, 0x101) { $null = [Native.Api]::PostMessageW($app.MainWindowHandle, $message, $key, 0) } } }
function Test-Menu { (Find-All ([Windows.Automation.ControlType]::Button) | ForEach-Object { $_.Current.Name }) -contains 'Delete' }

Test 'the arrow keys move in a menu, and Escape closes it' {
    Open-App $gallery
    Push-Button File; $null = Wait-For 'the menu' { Test-Menu }
    Send-Keys 0x28, 0x28, 0x0D; Wait-Text 'The last one was: Delete'
    Push-Button File; $null = Wait-For 'the menu' { Test-Menu }
    Send-Keys 0x1B; $null = Wait-For 'the end of the menu' { -not (Test-Menu) }
    Close-App
}

# Sends the window a message of the mouse, as Windows does when somebody uses it there.
function Send-Mouse($message, $button, $x, $y) { $null = [Win.Api]::PostMessage($app.MainWindowHandle, $message, [IntPtr]$button, [IntPtr]((([int]$y) -shl 16) -bor [int]$x)) }
function Get-Middle($type, $name) {
    $area = (Find-Control $type $name).Current.BoundingRectangle
    $point = [int[]]@(($area.X + $area.Width / 2), ($area.Y + $area.Height / 2))
    $null = [Win.Api]::ScreenToClient($app.MainWindowHandle, $point)
    $point
}

Test 'a long list shows its rows while the wheel turns, and the last one works' {
    Open-App (Build-App rows.main)
    Wait-Text 'Opened: 0'
    function Find-Row($name) { (Find-All ([Windows.Automation.ControlType]::Button) | ForEach-Object { $_.Current.Name }) -contains $name }
    if (Find-Row 'Row 3000') { throw 'the last row is drawn already' }
    # The wheel says where the mouse is on the screen, not in the window.
    $area = $app.MainWindowHandle; $at = [Windows.Automation.AutomationElement]::FromHandle($area).Current.BoundingRectangle
    $place = [IntPtr]((([int]$at.Y + 250) -shl 16) -bor (([int]$at.X + 100) -band 0xffff))
    foreach ($step in 1..4) { $null = [Win.Api]::PostMessage($area, 0x20A, [IntPtr](-120 -shl 16), $place); Start-Sleep -Milliseconds 50 } # WM_MOUSEWHEEL
    $null = Wait-For 'rows further down' { Find-Row 'Row 30' }
    foreach ($step in 1..60) { $null = [Win.Api]::PostMessage($area, 0x20A, [IntPtr](-30000 -shl 16), $place) }
    $null = Wait-For 'the last row' { Find-Row 'Row 3000' }
    if (Find-Row 'Row 1') { throw 'the first row is still drawn' }
    Push-Button 'Row 3000'; Wait-Text 'Opened: 3000'
    # The window has a zoom, so the place of the mouse is another one on the screen than in the app.
    $x, $y = Get-Middle ([Windows.Automation.ControlType]::Text) 'Opened: 3000'
    Send-Mouse 0x204 2 $x $y; Send-Mouse 0x205 0 $x $y
    Push-Button 'Close the row'; Wait-Text 'Opened: 0'
    # The same for the part that moves the window: Windows asks with WM_NCHITTEST, and 2 is a title bar.
    $x, $y = Get-Middle ([Windows.Automation.ControlType]::Text) 'This moves the window'
    $moves = { param($y) $point = [int[]]@($x, $y); $null = [Win.Api]::ClientToScreen($app.MainWindowHandle, $point)
        [Win.Api]::SendMessage($app.MainWindowHandle, 0x84, [IntPtr]::Zero, [IntPtr](($point[1] -shl 16) -bor ($point[0] -band 0xffff))) -eq 2 }
    $null = Wait-For 'the last line to move the window' { & $moves $y }
    if (& $moves ($y / 1.5)) { throw 'a row moves the window' }
    Close-App
}

Test 'the right mouse button opens a menu' {
    Open-App $gallery
    Push-Button Panels
    $x, $y = Get-Middle ([Windows.Automation.ControlType]::Text) 'Click here with the right mouse button.'
    Send-Mouse 0x204 2 $x $y; Send-Mouse 0x205 0 $x $y
    Push-Button Copy; Wait-Text 'The last one was: Copy'
    Close-App
}

Test 'the line between two parts moves with the mouse' {
    Open-App $gallery
    Push-Button Panels; Wait-Text '200 wide'
    # A window that comes to the front ends a movement with the mouse, and other tests open some at the same time. Then it starts again.
    foreach ($try in 1..3) {
        $x, $y = Get-Middle ([Windows.Automation.ControlType]::Button) Resize
        Send-Mouse 0x200 0 $x $y; Send-Mouse 0x201 1 $x $y
        foreach ($step in 1..10) { Send-Mouse 0x200 1 ($x + 10 * $step) $y; Start-Sleep -Milliseconds 30 }
        Send-Mouse 0x202 0 ($x + 100) $y
        try {
            $null = Wait-For 'a wider left part' { (Find-All ([Windows.Automation.ControlType]::Text) | ForEach-Object { $_.Current.Name }) -match 'left part is (2[5-9]|3\d)\d wide' } 8
            break
        } catch { if ($try -eq 3) { throw } }
    }
    Close-App
}
