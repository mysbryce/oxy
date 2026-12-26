# The `oxy` command: a new app of each kind tests itself with `oxy test`, and runs with `oxy dev`. `pack.ps1` builds them.

. tests/windows/apps.ps1

# The window that `oxy dev` opened. The first build of a new app takes a while.
function Find-Window($title, $run) {
    $found = Wait-For "the window '$title'" {
        if ($run.HasExited) { throw "oxy stopped with exit code $($run.ExitCode)" }
        Get-Process | Where-Object { $_.MainWindowTitle -eq $title } | Select-Object -First 1
    } 300 # The first build of a native app, while every other topic builds too.
    $null = $found.Handle # without this, ExitCode stays empty
    $found
}

Test 'oxy doctor finds what is here, and says what is missing' {
    $path = $env:PATH
    try {
        foreach ($case in @{ Path = $path; Code = 0; Words = 'ok       Blood 0.', 'ok       Clang ', "ok       Visual Studio's C++ tools", 'ok       Windows SDK 10.' }, @{ Path = "$env:SystemRoot\System32"; Code = 1; Words = 'missing  Blood 0.', 'winget install Git.Git' }) {
            $env:PATH = $case.Path
            $said = cmd /c "`"$oxy`" doctor 2>&1" | Out-String
            if ($LASTEXITCODE -ne $case.Code) { throw "exit code $LASTEXITCODE`: $said" }
            foreach ($word in $case.Words) { if (-not $said.Contains($word)) { throw "'$word' is missing in: $said" } }
        }
    } finally { $env:PATH = $path }
}

# Both apps build at the same time. They are separate workspaces, so Blood allows it.
$runs = @{}
foreach ($made in $apps) { $runs[$made] = Start-Oxy $made test }
foreach ($made in $apps) { Test "oxy test passes in $made" { Stop-Oxy $runs[$made] 0 } }

Test 'a test cannot change what the app has saved, or wait for a dialog, and it can use a select' {
    $saved = "$env:LOCALAPPDATA\new-web\settings.json"
    $null = New-Item -ItemType Directory -Force (Split-Path $saved)
    [IO.File]::WriteAllText($saved, 'mine')
    $page = "$temp\new-web\src-webview\index.html"
    $good = [IO.File]::ReadAllText($page)
    # The same page and tests as on Linux.
    $shared = [IO.File]::ReadAllText('tests\linux\cli.py').Replace("`r", '')
    $select, $apart = foreach ($name in 'SELECT', 'APART') { [regex]::Match($shared, "(?s)\n$name = `"`"`"(.+?)`"`"`"\n").Groups[1].Value }
    if (-not $select -or -not $apart) { throw 'tests\linux\cli.py has no SELECT or no APART' }
    [IO.File]::WriteAllText($page, $good.Replace('</html>', "$select</html>"))
    [IO.File]::WriteAllText("$($side['new-web'])\apart_tests.blood", $apart)
    try { Stop-Oxy (Start-Oxy new-web test "$temp\apart.txt") 0 } finally {
        [IO.File]::WriteAllText($page, $good)
        Remove-Item "$($side['new-web'])\apart_tests.blood"
    }
    if ([IO.File]::ReadAllText($saved) -ne 'mine') { throw "the test wrote into $saved" }
    if (Test-Path "$($side['new-web'])\.oxy\test") { throw 'the folder of the tests is still there' }
    Remove-Item $saved
}

foreach ($made in $apps) {
    $code = "$($side[$made])\state\state.blood"
    $good = [IO.File]::ReadAllText($code)
    [IO.File]::WriteAllText($code, $good.Replace('s.count + 1', 's.count + 2'))
    $runs[$made] = Start-Oxy $made test "$temp\$made.txt"
}
foreach ($made in $apps) {
    Test "oxy test says which step failed in $made" {
        Stop-Oxy $runs[$made] 1
        $said = [IO.File]::ReadAllText("$temp\$made.txt") + [IO.File]::ReadAllText("$temp\$made.txt.out")
        if ($said -notmatch 'step 3: the window shows "(new-web )?Count: 2') { throw $said }
    }
    $code = "$($side[$made])\state\state.blood"
    [IO.File]::WriteAllText($code, [IO.File]::ReadAllText($code).Replace('s.count + 2', 's.count + 1'))
}

Test 'oxy dev starts the web tool, shows its page, and stops it' {
    $settings = "$temp\new-web\src-oxy\oxy.json"
    $good = [IO.File]::ReadAllText($settings)
    [IO.File]::WriteAllText($settings, '{ "page": "../src-webview", "dev": "powershell -NoProfile -ExecutionPolicy Bypass -File serve.ps1", "devUrl": "http://localhost:5179" }')
    [IO.File]::WriteAllText("$temp\new-web\src-webview\serve.ps1", @'
Start-Sleep 1
$listener = New-Object Net.HttpListener
$listener.Prefixes.Add('http://localhost:5179/')
$listener.Start()
while ($true) {
    $request = $listener.GetContext()
    $request.Response.ContentType = 'text/html; charset=utf-8'
    $request.Response.Close([Text.Encoding]::UTF8.GetBytes([IO.File]::ReadAllText('index.html').Replace('Count:', 'Served:')), $true)
}
'@)
    $run = Start-Oxy new-web dev
    $script:app = Find-Window new-web $run
    Wait-Text 'Served: 0'
    Push-Button Add; Wait-Text 'Served: 1'
    Close-App
    Stop-Oxy $run 0
    $left = Get-NetTCPConnection -LocalPort 5179 -State Listen -ErrorAction SilentlyContinue
    if ($left) { throw 'the web tool still runs' }
    [IO.File]::WriteAllText($settings, $good)
}
