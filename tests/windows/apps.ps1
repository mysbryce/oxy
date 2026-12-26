# A new app of each kind, for the topics `cli` and `pack`.
if ($apps) { return }

. tests/windows/command.ps1

function Use-Counter {
    Wait-Text 'Count: 0'
    Push-Button Add; Wait-Text 'Count: 1'
    Push-Button Reset; Wait-Text 'Count: 0'
    Close-App
}

# Not `$name`: that is the name of the test inside `Test`.
$apps = 'new-native', 'new-web'
# Where the Blood code of each app is, and what `oxy build` makes.
$side = @{ 'new-native' = "$temp\new-native"; 'new-web' = "$temp\new-web\src-oxy" }

Test 'oxy new makes an app of each kind' {
    Push-Location $temp
    try { & $oxy new new-native --native; & $oxy new new-web --webview } finally { Pop-Location }
    foreach ($made in $apps) {
        Use-Copy "$($side[$made])\package.blood"
    }
}
