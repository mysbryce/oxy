# The same app in both front ends. It must behave the same in both.

foreach ($exe in $native, $webview) {
    Test "$(Split-Path -Leaf $exe) counts" {
        Open-App $exe
        Wait-Text 'Count: 0'
        Push-Button Add; Wait-Text 'Count: 1'
        Push-Button Add; Wait-Text 'Count: 2'
        Push-Button Reset; Wait-Text 'Count: 0'
        Close-App
    }
}
