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
