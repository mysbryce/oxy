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
# Two lanes run these topics at the same time, and Windows knows an app by its name. So each lane has names of its own.
$apps = if ($Topics -contains 'cli') { 'new-native', 'new-web' } else { 'pack-native', 'pack-web' }
$native, $web = $apps
# Where the Blood code of each app is, and what `oxy build` makes.
$side = @{ $native = "$temp\$native"; $web = "$temp\$web\src-oxy" }

Test 'oxy new makes an app of each kind' {
    Push-Location $temp
    try { & $oxy new $native --native; & $oxy new $web --webview } finally { Pop-Location }
    foreach ($made in $apps) {
        Use-Copy "$($side[$made])\package.blood"
    }
}
