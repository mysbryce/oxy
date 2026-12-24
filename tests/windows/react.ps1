# `cli.ps1` runs this. The React example tests itself through its dev server, gets its types from Blood, and builds.

$types = "$temp\react\src-webview\src\oxy.d.ts"

Test 'the React example passes its tests, and gets its types' {
    Copy-Item "$copy\examples\react" "$temp\react" -Recurse
    $file = "$temp\react\src-oxy\package.blood"
    [IO.File]::WriteAllText($file, [IO.File]::ReadAllText($file).Replace('https://github.com/mysbryce/oxy', "file:///$($copy.Replace('\', '/'))"))
    Remove-Item $types
    Push-Location "$temp\react\src-webview"
    try { cmd /c 'npm ci --no-audit --no-fund 2>&1' | Out-Null } finally { Pop-Location }
    if ($LASTEXITCODE) { throw 'npm ci failed' }
    Stop-Oxy (Start-Oxy react test "$temp\react.txt") 0
    $now, $saved = foreach ($file in $types, 'examples\react\src-webview\src\oxy.d.ts') { [IO.File]::ReadAllText((Resolve-Path $file)).Replace("`r", '') }
    if ($now -ne $saved) { throw 'examples/react/src-webview/src/oxy.d.ts is old: run `oxy test` there' }
}

Test 'oxy build makes the React example, and it runs from any folder' {
    Stop-Oxy (Start-Oxy react 'build folder' "$temp\react.txt") 0
    Open-App "$temp\react\src-oxy\release\react\react.exe" $env:SystemRoot
    Wait-Text '0 tasks left'
    Close-App
}

Test 'a message that the app does not have stops oxy build' {
    $page = "$temp\react\src-webview\src\App.tsx"
    [IO.File]::WriteAllText($page, [IO.File]::ReadAllText($page).Replace('"RemoveDone"', '"RemoveAll"'))
    $run = Start-Oxy react 'build folder' "$temp\react.txt"
    if (-not $run.WaitForExit(180000) -or $run.ExitCode -eq 0) { throw 'it built' }
    $said = [IO.File]::ReadAllText("$temp\react.txt") + [IO.File]::ReadAllText("$temp\react.txt.out")
    if (-not $said.Contains("not assignable to parameter of type 'Msg'")) { throw $said }
}
