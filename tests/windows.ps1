# Opens the example apps on Windows, uses them the way a person would, and attacks the bridge.
# Run it from a Developer PowerShell for Visual Studio: powershell -ExecutionPolicy Bypass -File tests/windows.ps1
# Keep this file plain ASCII: Windows PowerShell reads it in the system's code page.
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot
Set-Location $repo
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
Add-Type -Namespace Win -Name Api -MemberDefinition '[DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l); [DllImport("user32.dll")] public static extern bool ScreenToClient(IntPtr window, int[] point);'
$temp = Join-Path ([IO.Path]::GetTempPath()) "oxy-tests-$PID"
$null = New-Item -ItemType Directory $temp
$failed = 0
$app = $null

function Build-App($entry) {
    $exe = Join-Path $temp "$entry.exe"
    blood build $entry -o $exe | Out-Host
    if ($LASTEXITCODE -ne 0) { throw "blood build $entry failed" }
    $exe
}

# Repeats $check until it returns something, for up to 20 seconds.
function Wait-For($what, $check) {
    $until = (Get-Date).AddSeconds(20)
    while ((Get-Date) -lt $until) {
        $found = & $check
        if ($found) { return $found }
        Start-Sleep -Milliseconds 100
    }
    throw "waited 20 s for $what"
}

function Open-App($exe, $folder = $repo) {
    $script:app = Start-Process $exe -WorkingDirectory $folder -NoNewWindow -PassThru
    $null = $app.Handle # without this, ExitCode stays empty
    $null = Wait-For 'the window' {
        $app.Refresh()
        if ($app.HasExited) { throw "the app stopped with exit code $($app.ExitCode)" }
        $app.MainWindowHandle -ne 0
    }
}

function Find-All($type) {
    $kind = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::ControlTypeProperty), $type
    [Windows.Automation.AutomationElement]::FromHandle($app.MainWindowHandle).FindAll('Descendants', $kind)
}

function Wait-Text($want) {
    try {
        $null = Wait-For "'$want'" { $script:seen = (Find-All ([Windows.Automation.ControlType]::Text) | ForEach-Object { $_.Current.Name }) -join ''; $seen.Contains($want) }
    } catch { throw "$_, but the window shows '$seen'" }
}

function Push-Button($name) {
    (Find-Control ([Windows.Automation.ControlType]::Button) $name).GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
}

# Finds a control by the name a screen reader says.
function Find-Control($type, $name) {
    Wait-For "the control '$name'" { Find-All $type | Where-Object { $_.Current.Name -eq $name } | Select-Object -First 1 }
}

# Clicks a text field and types, by sending the window its messages. The mouse and keyboard stay free.
function Send-Text($name, $text) {
    $area = (Find-Control ([Windows.Automation.ControlType]::Edit) $name).Current.BoundingRectangle
    $point = [int[]]@(($area.X + $area.Width / 2), ($area.Y + $area.Height / 2))
    $null = [Win.Api]::ScreenToClient($app.MainWindowHandle, $point)
    $at = [IntPtr](($point[1] -shl 16) -bor $point[0])
    foreach ($message in @(0x200, 0), @(0x201, 1), @(0x202, 0)) { $null = [Win.Api]::PostMessage($app.MainWindowHandle, $message[0], [IntPtr]$message[1], $at) } # move, down, up
    foreach ($letter in $text.ToCharArray()) { $null = [Win.Api]::PostMessage($app.MainWindowHandle, 0x102, [IntPtr][int]$letter, [IntPtr]1) } # WM_CHAR
}

function Switch-Box($name) {
    $toggle = (Find-Control ([Windows.Automation.ControlType]::CheckBox) $name).GetCurrentPattern([Windows.Automation.TogglePattern]::Pattern)
    $before = $toggle.Current.ToggleState
    $toggle.Toggle()
    $null = Wait-For "'$name' to flip" { $toggle.Current.ToggleState -ne $before }
}

function Close-App {
    $null = $app.CloseMainWindow()
    if (-not $app.WaitForExit(10000)) { throw 'the app did not close in 10 s' }
    if ($app.ExitCode -ne 0) { throw "the app closed with exit code $($app.ExitCode)" }
}

function Test($name, $body) {
    try { & $body; Write-Host "ok    $name" }
    catch { Write-Host "FAIL  $name`: $_"; $script:failed++ }
    finally { if ($app -and -not $app.HasExited) { $app.Kill() } }
}

# A folder that the webview example takes for the repository, with $html as its page.
function New-Page($name, $html) {
    $folder = Join-Path $temp $name
    $page = New-Item -ItemType Directory (Join-Path $folder 'examples/webview/page')
    [IO.File]::WriteAllText((Join-Path $page 'index.html'), $html)
    $folder
}

$native = Build-App counter.native.main
$parts = Build-App native.main
$webview = Build-App counter.webview.main
$calls = Build-App webview.main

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

Test 'a page calls an allowed function, and no other' {
    Open-App $calls
    Push-Button Greet; Wait-Text 'Hello, Ann! This is Blood.'
    Push-Button 'Not allowed'; Wait-Text 'The app does not allow "delete_everything".'
    Close-App
}

Test 'a missing page is an error' {
    $app = Start-Process $calls -WorkingDirectory $temp -NoNewWindow -PassThru
    $null = $app.Handle
    if (-not $app.WaitForExit(10000)) { $app.Kill(); throw 'the app kept running' }
    if ($app.ExitCode -ne 1) { throw "exit code $($app.ExitCode)" }
}

Test 'closing before the page loads is not an error' {
    foreach ($wait in 0, 100, 200, 300) { Open-App $calls; Start-Sleep -Milliseconds $wait; Close-App }
}

# The other website. It gets the app's `oxy` object, and must still get no answers.
$other = @'
<!doctype html><p id="a"></p>
<script>
  let raw = "nothing";
  chrome.webview.addEventListener("message", (e) => raw = JSON.stringify(e.data));
  chrome.webview.postMessage(JSON.stringify({ id: "x", name: "greet", args: { name: "other" } }));
  Promise.race([oxy.call("greet", { name: "other" }), new Promise((done) => setTimeout(done, 1500, "nothing"))])
    .then((answer) => a.textContent = `The other site got ${answer} and ${raw}.`);
</script>
'@
$frame = @'
<!doctype html>
<script>
  try { chrome.webview.postMessage(JSON.stringify({ id: "frame", name: "greet", args: { name: "frame" } })); } catch {}
  parent.postMessage(typeof window.oxy, "*");
</script>
'@
$listener = New-Object Net.HttpListener
$listener.Prefixes.Add('http://localhost:5178/')
$listener.Start()
$server = [PowerShell]::Create().AddScript({
    param($listener, $other, $frame)
    while ($listener.IsListening) {
        $request = $listener.GetContext()
        $html = if ($request.Request.Url.AbsolutePath -eq '/frame') { $frame } else { $other }
        $bytes = [Text.Encoding]::UTF8.GetBytes($html)
        $request.Response.ContentType = 'text/html; charset=utf-8'
        $request.Response.Close($bytes, $true)
    }
}).AddArgument($listener).AddArgument($other).AddArgument($frame)
$null = $server.BeginInvoke()

Test 'another website in the window cannot call the app' {
    Open-App $calls (New-Page other '<!doctype html><script>oxy.call("greet", { name: "own" }).then(() => location.href = "http://localhost:5178/")</script>')
    Wait-Text 'The other site got nothing and nothing.'
    Close-App
}

Test 'a foreign frame cannot call the app' {
    Open-App $calls (New-Page frame @'
<!doctype html><p id="a"></p><iframe src="http://localhost:5178/frame"></iframe>
<script>
  let answer = "nothing", type = "no message";
  chrome.webview.addEventListener("message", (e) => { if (e.data.id === "frame") answer = JSON.stringify(e.data); });
  addEventListener("message", (e) => {
    type = e.data;
    setTimeout(() => a.textContent = `In the frame, oxy is ${type}. It got ${answer}.`, 1500);
  });
</script>
'@)
    Wait-Text 'In the frame, oxy is undefined. It got nothing.'
    Close-App
}

$listener.Stop()
Set-Location $repo
Remove-Item -Recurse -Force $temp -ErrorAction SilentlyContinue
if ($failed) { Write-Host "$failed failed"; exit 1 }
Write-Host 'all window tests passed'
