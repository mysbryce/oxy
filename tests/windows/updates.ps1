# An installed app opens its links, and replaces itself with a newer version from a server on this computer.
if (-not $env:CI) { Write-Host 'skip  updates: they need a computer that nobody uses'; return }
. tests/windows/command.ps1

$folder = "$temp\new-updates\src-oxy"
$home1 = "$env:LOCALAPPDATA\Programs\new-updates\new-updates.exe"
$first = "$folder\release\new-updates-0.1.0.msi"
$newer = "$folder\release\new-updates-0.2.0-setup.exe"

function Find-Updated { Wait-For 'the installed app' { Get-Process new-updates -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1 } 60 }

Test 'oxy key makes a key once, and oxy build signs with it' {
    Push-Location $temp
    try { & $oxy new new-updates --webview } finally { Pop-Location }
    Stop-Oxy (Start-Oxy new-updates key "$temp\key.txt") 0
    Stop-Oxy (Start-Oxy new-updates key "$temp\again.txt") 0
    $said = [IO.File]::ReadAllText("$temp\key.txt")
    if ($said -ne [IO.File]::ReadAllText("$temp\again.txt")) { throw 'the second key is another one' }
    $key = [regex]::Match($said, '"key": "([^"]+)"').Groups[1].Value

    Copy-Item tests\updates\app.txt "$folder\main.blood"
    Copy-Item tests\updates\page.html "$temp\new-updates\src-webview\index.html"
    Remove-Item "$folder\state", "$folder\tests" -Recurse
    [IO.File]::WriteAllText("$folder\oxy.json", "{ `"page`": `"../src-webview`", `"links`": `"new-updates`", `"files`": [`"newnote`"], `"updates`": `"http://localhost:5181`", `"key`": `"$key`" }")
    Use-Copy "$folder\package.blood"
    $manifest = [IO.File]::ReadAllText("$folder\package.blood").Replace('"oxy.desktop"', '"oxy.update"').Replace('pkg/oxy/desktop', 'pkg/oxy/update')
    foreach ($version in '0.1.0', '0.2.0') {
        [IO.File]::WriteAllText("$folder\package.blood", $manifest.Replace('version: "0.1.0"', "version: `"$version`""))
        Stop-Oxy (Start-Oxy new-updates 'build setup' "$temp\build.txt") 0
    }
    foreach ($made in $first, $newer, "$folder\release\update-windows.json") { if (-not (Test-Path $made)) { throw "$made is missing: $([IO.File]::ReadAllText("$temp\build.txt"))" } }
}

[IO.File]::WriteAllText("$temp\serve-updates.ps1", @'
$listener = New-Object Net.HttpListener
$listener.Prefixes.Add('http://localhost:5181/')
$listener.Start()
while ($true) {
    $request = $listener.GetContext()
    $file = Join-Path $args[0] $request.Request.Url.LocalPath
    if (Test-Path $file -PathType Leaf) { $request.Response.Close([IO.File]::ReadAllBytes($file), $true) }
    else { $request.Response.StatusCode = 404; $request.Response.Close() }
}
'@)
$server = Start-Process powershell "-NoProfile -ExecutionPolicy Bypass -File `"$temp\serve-updates.ps1`" `"$folder\release`"" -NoNewWindow -PassThru

try {
    Test 'a link starts the installed app, and an open one gets the next link' {
        Install "/i `"$first`"" 0
        Start-Process 'new-updates://open?id=5'
        $script:app = Find-Updated
        $null = $app.Handle
        Wait-Text 'Link: new-updates://open/?id=5' # Windows adds the slash
        Start-Process 'new-updates://second'
        Wait-Text 'Link: new-updates://second'
        $null = Wait-For 'the one that brought the link to end' { @(Get-Process new-updates).Count -eq 1 }
    } installer
    Test 'a double click on a file of the app opens it with the app' {
        Set-Content "$temp\my list.newnote" 'text'
        Start-Process "$temp\my list.newnote"
        $script:app = Find-Updated
        $null = $app.Handle
        Wait-Text "Link: $((Get-Item "$temp\my list.newnote").FullName)"
    } installer
    Test 'a new version that somebody has changed is refused' {
        Open-App $home1
        $good = [IO.File]::ReadAllBytes($newer)
        [IO.File]::WriteAllBytes($newer, $good + [byte]0)
        try {
            Push-Button Check; Wait-Text 'Updates: Ready 0.2.0'
            Push-Button Update; Wait-Text 'not the file that the developer signed'
        } finally { [IO.File]::WriteAllBytes($newer, $good) }
    } installer
    Test 'the app replaces itself with the new version, and opens again' {
        Open-App $home1
        Push-Button Check; Wait-Text 'Updates: Ready 0.2.0'
        Push-Button Update
        if (-not $app.WaitForExit(60000)) { throw 'the old version stays open' }
        $script:app = Find-Updated
        $null = $app.Handle
        if ($app.Path -ne $home1) { throw "it opened $($app.Path)" }
        Wait-Text 'This is 0.2.0'
        Push-Button Check; Wait-Text 'Updates: Newest'
        Close-App
        $null = Wait-For 'the end of the installer' { -not (Get-Item "$env:TEMP\oxy-setup-*" -ErrorAction SilentlyContinue) }
        Install "/x `"$folder\release\new-updates-0.2.0.msi`"" 0
        if (Test-Path HKCU:\Software\Classes\new-updates) { throw 'Windows still knows the links' }
        if ((Test-Path HKCU:\Software\Classes\.newnote) -or (Test-Path HKCU:\Software\Classes\new-updates.newnote)) { throw 'Windows still knows the files' }
    } installer
} finally { Stop-Process $server -ErrorAction SilentlyContinue }
