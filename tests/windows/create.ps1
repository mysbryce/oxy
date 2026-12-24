# `oxy create` with a page from Vite. The Linux tests also answer its questions and let its tools fail.
. tests/windows/command.ps1

# The Linux tests also run such an app. Here it is about the names of the programs, such as `npm.cmd`.
Test 'oxy create makes an app with Vite, and npm installs its packages' {
    Push-Location $temp
    try { & $oxy create new-vite --vite vue-ts; if ($LASTEXITCODE) { throw "exit code $LASTEXITCODE" } } finally { Pop-Location }
    $page = "$temp\new-vite\src-webview"
    foreach ($file in 'src\App.vue', 'src\oxy.d.ts', 'node_modules\vite\package.json') { if (-not (Test-Path "$page\$file")) { throw "there is no $file" } }
    if (-not [IO.File]::ReadAllText("$page\src\App.vue").Contains('oxy.onState')) { throw 'the page is not Oxy''s starter' }
}
