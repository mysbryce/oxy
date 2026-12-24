# The `oxy` command: a new app of each kind runs with `oxy dev`, tests itself with `oxy test` and builds with `oxy build`.

$oxy = Build-App oxy.cli.main

# New apps get Oxy from GitHub. These get this working copy instead, from a Git repository made of its files.
$copy = Join-Path $temp 'oxy-copy'
git ls-files --cached --others --exclude-standard | Where-Object { Test-Path $_ } | ForEach-Object {
    $null = New-Item -ItemType Directory -Force (Split-Path (Join-Path $copy $_))
    Copy-Item $_ (Join-Path $copy $_)
}
git -C $copy init -q -b main
git -C $copy -c core.safecrlf=false add -A
git -C $copy -c user.name=test -c user.email=test@localhost commit -q -m copy
git -C $copy tag "v$([regex]::Match([IO.File]::ReadAllText('pkg\oxy\package.blood'), 'version: "(.+?)"').Groups[1].Value)"
$env:BLOOD_PKG_ALLOW_LOCAL = '1'

function Start-Oxy($name, $verb, $log) {
    $extra = if ($log) { @{ RedirectStandardError = $log; RedirectStandardOutput = "$log.out" } } else { @{} }
    $run = Start-Process $oxy $verb -WorkingDirectory "$temp\$name" -NoNewWindow -PassThru @extra
    $null = $run.Handle
    $run | Add-Member log $log -PassThru
}

function Stop-Oxy($run, $code) {
    # A first build of a native app and its installer can take more than a minute on a slow machine.
    if (-not $run.WaitForExit(180000)) { $run.Kill(); throw "oxy kept running: $(if ($run.log) { [IO.File]::ReadAllText($run.log) })" }
    if ($run.ExitCode -ne $code) { throw "oxy ended with exit code $($run.ExitCode): $(if ($run.log) { [IO.File]::ReadAllText($run.log) })" }
}

# The window that `oxy dev` opened. The first build of a new app takes a while.
function Find-Window($title, $run) {
    $found = Wait-For "the window '$title'" {
        if ($run.HasExited) { throw "oxy stopped with exit code $($run.ExitCode)" }
        Get-Process | Where-Object { $_.MainWindowTitle -eq $title } | Select-Object -First 1
    } 120
    $null = $found.Handle # without this, ExitCode stays empty
    $found
}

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
        $file = "$($side[$made])\package.blood"
        $text = [IO.File]::ReadAllText($file)
        if (-not $text.Contains('https://github.com/mysbryce/oxy')) { throw "$made does not get Oxy from GitHub" }
        [IO.File]::WriteAllText($file, $text.Replace('https://github.com/mysbryce/oxy', "file:///$($copy.Replace('\', '/'))"))
    }
}

# The Linux tests also run such an app. Here it is about the names of the programs, such as `npm.cmd`.
Test 'oxy create makes an app with Vite, and npm installs its packages' {
    Push-Location $temp
    try { & $oxy create new-vite --vite vue-ts; if ($LASTEXITCODE) { throw "exit code $LASTEXITCODE" } } finally { Pop-Location }
    $page = "$temp\new-vite\src-webview"
    foreach ($file in 'src\App.vue', 'src\oxy.d.ts', 'node_modules\vite\package.json') { if (-not (Test-Path "$page\$file")) { throw "there is no $file" } }
    if (-not [IO.File]::ReadAllText("$page\src\App.vue").Contains('oxy.onState')) { throw 'the page is not Oxy''s starter' }
}

Test 'a mistake in a style file stops oxy dev and shows the line' {
    $style = "$temp\new-native\app.style"
    $good = [IO.File]::ReadAllText($style)
    [IO.File]::WriteAllText($style, "buton { color: red }`n$good")
    Stop-Oxy (Start-Oxy new-native dev "$temp\mistake.txt") 1
    [IO.File]::WriteAllText($style, $good)
    $said = [IO.File]::ReadAllText("$temp\mistake.txt")
    if (-not $said.StartsWith('app.style:1:1: there is no element `buton`')) { throw $said }
}

# Both apps build at the same time. They are separate workspaces, so Blood allows it.
$runs = @{}
foreach ($made in $apps) { $runs[$made] = Start-Oxy $made dev }
foreach ($made in $apps) {
    Test "oxy dev runs $made" {
        $script:app = Find-Window $made $runs[$made]
        Use-Counter
        Stop-Oxy $runs[$made] 0
    }
}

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
    if (Test-Path "$($side['new-web'])\.blood\oxy-test") { throw 'the folder of the tests is still there' }
    Remove-Item $saved
}

foreach ($made in $apps) {
    $code = "$($side[$made])\main.blood"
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
    $code = "$($side[$made])\main.blood"
    [IO.File]::WriteAllText($code, [IO.File]::ReadAllText($code).Replace('s.count + 2', 's.count + 1'))
}

foreach ($made in $apps) { $runs[$made] = Start-Oxy $made build }
foreach ($made in $apps) {
    Test "oxy build makes $made, and it runs from any folder" {
        Stop-Oxy $runs[$made] 0
        Expand-Archive "$($side[$made])\release\$made-0.1.0-portable.zip" "$temp\portable"
        Open-App "$temp\portable\$made\$made.exe" $env:SystemRoot
        Use-Counter
    }
}

if ($env:CI) {
    $installed = "$env:LOCALAPPDATA\Programs\new-web"
    $start = "$env:APPDATA\Microsoft\Windows\Start Menu\Programs\My new app.lnk"
    $notify = 'HKCU:\Software\Classes\AppUserModelId\new-web'

    function Install($arguments, $code) {
        $run = Start-Process msiexec "$arguments /qn /l*v `"$temp\install.txt`"" -Wait -PassThru
        if ($run.ExitCode -ne $code) { throw "exit code $($run.ExitCode): $((Get-Content "$temp\install.txt" | Select-Object -Last 30) -join "`n")" }
    }

    # What Windows knows about the installed app.
    function Find-Installed { Get-Package 'My new app' -ProviderName msi -ErrorAction SilentlyContinue }

    # The window of an installer runs from a folder of its own, as `setup.exe`.
    function Open-Setup($made) {
        $script:setup = Start-Process (Get-ChildItem "$($side[$made])\release\*-setup.exe").FullName -PassThru
        $null = $setup.Handle
        $script:app = Wait-For 'the window of the installer' { Get-Process setup -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1 }
        if ($app.MainWindowTitle -ne "$made Setup") { throw "its title is '$($app.MainWindowTitle)'" }
    }
    function Wait-Setup($made) {
        if (-not $setup.WaitForExit(20000)) { throw 'the installer still runs' }
        $left = @(Get-Item "$env:TEMP\oxy-setup-*", "$env:LOCALAPPDATA\$made-setup" -ErrorAction SilentlyContinue)
        if ($left) { throw "the installer left files: $left" }
    }

    foreach ($made in $apps) {
        Test "the installer with a window installs and opens $made" {
            Open-Setup $made
            Push-Button Install; Wait-Text "$made is ready."
            Push-Button Open
            Wait-Setup $made
            $script:app = Wait-For 'the installed app' { Get-Process $made -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1 }
            $null = $app.Handle # without this, ExitCode stays empty
            if ($app.Path -ne "$env:LOCALAPPDATA\Programs\$made\$made.exe") { throw "it opened $($app.Path)" }
            Use-Counter
            Install "/x `"$($side[$made])\release\$made-0.1.0.msi`"" 0
        }
    }
    Test 'the installer puts the app in the Start menu, and a newer one takes its place' {
        [IO.File]::WriteAllText("$temp\new-web\src-oxy\oxy.json", '{ "title": "My new app", "publisher": "Me", "page": "../src-webview" }')
        foreach ($version in '0.1.0', '0.2.0') {
            $manifest = "$temp\new-web\src-oxy\package.blood"
            [IO.File]::WriteAllText($manifest, [IO.File]::ReadAllText($manifest).Replace('version: "0.1.0"', "version: `"$version`""))
            Stop-Oxy (Start-Oxy new-web 'build msi') 0
            Install "/i `"$temp\new-web\src-oxy\release\new-web-$version.msi`"" 0
            $entry = @(Find-Installed)
            if ($entry.Count -ne 1 -or $entry[0].Version -ne $version) {
                reg query HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall /s; reg query HKLM\Software\Microsoft\Windows\CurrentVersion\Uninstall /s /f 'My new app'
                Get-ChildItem "$env:LOCALAPPDATA\Programs" -Recurse | ForEach-Object FullName
                Get-Content "$temp\install.txt" | Select-String 'Executing op|Component: C|return value|ALLUSERS|Privileged|Feature: App' | ForEach-Object { "$_" }
                throw "Windows knows: $($entry | Out-String)"
            }
            if (-not (Test-Path $start)) { throw 'the app is not in the Start menu' }
            Open-App "$installed\new-web.exe" $env:SystemRoot
            Use-Counter
        }
    }
    Test 'an older installer does not replace a newer app' {
        Install "/i `"$temp\new-web\src-oxy\release\new-web-0.1.0.msi`"" 1603
        if (@(Find-Installed)[0].Version -ne '0.2.0') { throw 'the newer app is gone' }
    }
    Test 'Windows removes the app with all its files' {
        New-Item $notify -Force | Out-Null # `notify` makes this one
        Install "/x `"$temp\new-web\src-oxy\release\new-web-0.2.0.msi`"" 0
        foreach ($left in $installed, $start, $notify) { if (Test-Path $left) { throw "$left is still there" } }
        if (Find-Installed) { throw 'the app is still in the list' }
    }
    foreach ($made in $apps) { $runs[$made] = Start-Oxy $made installer }
    foreach ($made in $apps) { $null = $runs[$made].WaitForExit(20000); $runs[$made] = Start-Oxy "$($side[$made].Substring("$temp\".Length))\installer" test }
    foreach ($made in $apps) { Test "oxy installer makes an installer for $made that passes its test" { Stop-Oxy $runs[$made] 0 } }
    Test 'oxy build uses the installer that the developer has changed' {
        $main = "$temp\new-native\installer\main.blood"
        [IO.File]::WriteAllText($main, [IO.File]::ReadAllText($main).Replace('It is only for you', 'Hello from my installer'))
        Stop-Oxy (Start-Oxy new-native 'build setup') 0
        Open-Setup new-native
        Wait-Text 'Hello from my installer'
        Push-Button Close
        Wait-Setup new-native
    }
    . "$PSScriptRoot\updates.ps1"
} else { Write-Host 'skip  the installer: it needs a computer that nobody uses' }

Test 'oxy dev starts the web tool, shows its page, and stops it' {
    [IO.File]::WriteAllText("$temp\new-web\src-oxy\oxy.json", '{ "page": "../src-webview", "dev": "powershell -NoProfile -ExecutionPolicy Bypass -File serve.ps1", "devUrl": "http://localhost:5179" }')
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
}
. "$PSScriptRoot\react.ps1"
