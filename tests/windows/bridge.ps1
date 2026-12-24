# Attacks the bridge: another website and a foreign frame try to call the app.

$calls = Build-App webview.main

# A folder that the webview example takes for the repository, with $html as its page.
function New-Page($name, $html) {
    $folder = Join-Path $temp $name
    $page = New-Item -ItemType Directory (Join-Path $folder 'examples/webview/page')
    [IO.File]::WriteAllText((Join-Path $page 'index.html'), $html)
    $folder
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
