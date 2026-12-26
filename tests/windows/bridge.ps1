# Attacks the bridge: another website and a foreign frame try to call the app.

$attacked = Build-App attacked.main

# A folder with $html as its page.
function New-Page($name, $html) {
    $folder = Join-Path $temp $name
    $null = New-Item -ItemType Directory $folder
    [IO.File]::WriteAllText((Join-Path $folder 'index.html'), $html)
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
    param($listener, $other, $frame, $wiki)
    $said = New-Object Collections.Generic.List[string]
    while ($listener.IsListening) {
        $request = $listener.GetContext()
        # `/say`, `/said` and `/forget` are for the website in `tests/view/wiki.html`.
        $html = switch ($request.Request.Url.AbsolutePath) {
            '/frame' { $frame }
            '/say' { $said.Add([Uri]::UnescapeDataString($request.Request.Url.Query.TrimStart('?'))); '' }
            '/said' { $said -join "`n" }
            '/forget' { $said.Clear(); '' }
            { $_ -in '/view', '/next', '/zoomed', '/popup' } { $wiki }
            default { $other }
        }
        $bytes = [Text.Encoding]::UTF8.GetBytes($html)
        $request.Response.ContentType = 'text/html; charset=utf-8'
        $request.Response.AddHeader('Access-Control-Allow-Origin', '*')
        if ($html -eq $wiki) { $request.Response.AddHeader('X-Frame-Options', 'DENY') }
        $request.Response.Close($bytes, $true)
    }
}).AddArgument($listener).AddArgument($other).AddArgument($frame).AddArgument([IO.File]::ReadAllText("$repo\tests\view\wiki.html"))
$null = $server.BeginInvoke()

Test 'another website in the window cannot call the app' {
    Open-App $attacked $repo (New-Page other '<!doctype html><script>oxy.call("greet", { name: "own" }).then(() => location.href = "http://localhost:5178/")</script>'), 'http://localhost:5178'
    Wait-Text 'The other site got nothing and nothing.'
    Close-App
}

Test 'a foreign frame cannot call the app' {
    Open-App $attacked $repo (New-Page frame @'
<!doctype html><p id="a"></p><iframe src="http://localhost:5178/frame"></iframe>
<script>
  let answer = "nothing", type = "no message";
  chrome.webview.addEventListener("message", (e) => { if (e.data.id === "frame") answer = JSON.stringify(e.data); });
  addEventListener("message", (e) => {
    type = e.data;
    setTimeout(() => a.textContent = `In the frame, oxy is ${type}. It got ${answer}.`, 1500);
  });
</script>
'@), 'http://localhost:5178'
    Wait-Text 'In the frame, oxy is undefined. It got nothing.'
    Close-App
}

Add-Type -TypeDefinition @'
using System; using System.Runtime.InteropServices;
public static class Keyboard {
    [StructLayout(LayoutKind.Sequential)] struct Input { public int Size, Flags; public IntPtr Active, Focus, Capture, Menu, Move, Caret; public int Left, Top, Right, Bottom; }
    [DllImport("user32.dll")] static extern bool GetGUIThreadInfo(uint thread, ref Input input);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr window, IntPtr process);
    [DllImport("user32.dll")] static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l);
    // Presses a key in what has the keyboard inside the window, also when another program is in front.
    public static void Press(IntPtr window, int key) {
        var input = new Input(); input.Size = Marshal.SizeOf(input); GetGUIThreadInfo(GetWindowThreadProcessId(window, IntPtr.Zero), ref input);
        PostMessage(input.Focus, 0x100, (IntPtr)key, (IntPtr)1); PostMessage(input.Focus, 0x101, (IntPtr)key, unchecked((IntPtr)(int)0xC0000001));
    }
}
'@

Test 'a view shows another website, does what the app says, and cannot call it' {
    Open-App $attacked $repo 'tests/view', 'http://localhost:5178'
    $read = { $script:seen = (Find-All ([Windows.Automation.ControlType]::Text) | ForEach-Object { $_.Current.Name }) -join ''; $seen }
    $null = Wait-For 'the button' { (& $read) -match 'Press the button|Wrong' } 60
    if ($seen -notmatch 'Wrong') { Push-Button Popup }
    $null = Wait-For 'the Tab key to leave the website' {
        if ((& $read) -match 'Leave with') { [Keyboard]::Press($app.MainWindowHandle, 9); Start-Sleep -Milliseconds 500 }
        $seen -match 'Goes on|Everything worked|Wrong'
    } 40
    try { $null = Wait-For 'the last step' { (& $read) -match 'Everything worked|Wrong' } 60 } catch {}
    if ($seen -notmatch 'Everything worked') { throw "the window shows '$seen'" }
    Close-App
}

$listener.Stop()
