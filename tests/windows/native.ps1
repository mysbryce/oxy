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
