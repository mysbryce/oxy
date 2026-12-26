# What `oxy build` and `oxy installer` make out of a new app of each kind. On Windows this is a topic of its own, because it takes as long as the rest of `cli`.

. tests/windows/apps.ps1

$runs = @{}
New-Item -ItemType Directory "$temp\new-native\assets" -Force | Out-Null
Copy-Item "$temp\new-native\icon.png" "$temp\new-native\assets"
$code = "$temp\new-native\view\view.blood"
$buttons = 'o.div(.{ className: "buttons" }, ['
[IO.File]::WriteAllText($code, [IO.File]::ReadAllText($code).Replace($buttons, "o.img(.{ src: `"assets/icon.png`", alt: `"Its icon`", height: 60.0 }),`n        $buttons"))
foreach ($made in $apps) { $runs[$made] = Start-Oxy $made build }
foreach ($made in $apps) {
    Test "oxy build makes $made, and it runs from any folder" {
        Stop-Oxy $runs[$made] 0
        Expand-Archive "$($side[$made])\release\$made-0.1.0-portable.zip" "$temp\portable"
        Open-App "$temp\portable\$made\$made.exe" $env:SystemRoot
        if ($made -eq 'new-native') {
            # Its words are as large as the picture when Windows could read the file, and as large as one line when not.
            $high = (Find-Control ([Windows.Automation.ControlType]::Text) 'Its icon').Current.BoundingRectangle.Height
            if ($high -lt 50) { throw "the picture is not there, and its words are $high pixels high" }
        }
        Use-Counter
    }
}

if ($env:CI) {
    $installed = "$env:LOCALAPPDATA\Programs\new-web"
    $start = "$env:APPDATA\Microsoft\Windows\Start Menu\Programs\My new app.lnk"
    $notify = 'HKCU:\Software\Classes\AppUserModelId\new-web'

    # What Windows knows about the installed app.
    function Find-Installed { Get-Package 'My new app' -ProviderName msi -ErrorAction SilentlyContinue }

    # The window of an installer runs from a folder of its own, as `setup.exe`.
    function Open-Setup($made) {
        $script:setup = Start-Process (Get-ChildItem "$($side[$made])\release\*-setup.exe").FullName -PassThru
        $null = $setup.Handle
        $script:app = Wait-For 'the window of the installer' { Get-Process setup -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowTitle -eq "$made Setup" } | Select-Object -First 1 }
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
        } installer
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
    } installer
    Test 'an older installer does not replace a newer app' {
        Install "/i `"$temp\new-web\src-oxy\release\new-web-0.1.0.msi`"" 1603
        if (@(Find-Installed)[0].Version -ne '0.2.0') { throw 'the newer app is gone' }
    } installer
    Test 'Windows removes the app with all its files' {
        New-Item $notify -Force | Out-Null # `notify` makes this one
        Install "/x `"$temp\new-web\src-oxy\release\new-web-0.2.0.msi`"" 0
        foreach ($left in $installed, $start, $notify) { if (Test-Path $left) { throw "$left is still there" } }
        if (Find-Installed) { throw 'the app is still in the list' }
    } installer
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
    } installer
} else { Write-Host 'skip  the installer: it needs a computer that nobody uses' }
