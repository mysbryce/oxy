# Attacks the rules for websites: a page tries every way out, and two servers note what arrives.

$attacked = Build-App attacked.main

# What `oxy dev` shows: a page from a server, with a WebSocket to the same server for its updates.
$devPage = @'
<!doctype html><p id="a"></p><script>
  new WebSocket("ws://127.0.0.1:5191/own-socket"), fetch("/own-fetch"), fetch("http://127.0.0.2:5192/out", { mode: "no-cors" });
  setTimeout(() => a.textContent = "The page is ready", 1000);
</script>
'@

# 5191 belongs to a website that the app lists, and 5192 to one that it does not. `/to/x` on the first one leads to the second.
$arrived = [Collections.Concurrent.ConcurrentQueue[string]]::new()
$sites = foreach ($place in @('127.0.0.1', 5191), @('127.0.0.2', 5192)) {
    $listener = New-Object Net.Sockets.TcpListener ([Net.IPAddress]$place[0]), $place[1]
    $listener.Start()
    $shell = [PowerShell]::Create().AddScript({
        param($listener, $site, $arrived, $devPage)
        while ($listener.Server.IsBound) {
            $client = try { $listener.AcceptTcpClient() } catch { break }
            try {
                $client.ReceiveTimeout = 500
                $stream = $client.GetStream()
                $path = "$((New-Object IO.StreamReader $stream).ReadLine())".Split(' ')[1]
                $arrived.Enqueue("$site $path")
                $answer = if ("$path".StartsWith('/to/')) { "307 Go`r`nLocation: http://127.0.0.2:5192/redirect-$($path.Substring(4))" } else { '200 OK' }
                $body = if ($path -eq '/') { $devPage } else { '' }
                $bytes = [Text.Encoding]::ASCII.GetBytes("HTTP/1.1 $answer`r`nAccess-Control-Allow-Origin: *`r`nContent-Type: text/html`r`nContent-Length: $($body.Length)`r`nConnection: close`r`n`r`n$body")
                $stream.Write($bytes, 0, $bytes.Length)
            } catch { $arrived.Enqueue("$site connection") } finally { $client.Close() }
        }
    }).AddArgument($listener).AddArgument($place[1]).AddArgument($arrived).AddArgument($devPage)
    $null = $shell.BeginInvoke()
    $listener
}

# Opens the app with these websites, waits until the page has tried everything, and returns what reached each server.
function Get-Arrived($page, $text, [string[]]$websites) {
    $line = ''
    while ($arrived.TryDequeue([ref]$line)) {}
    Open-App $attacked $repo (@($page) + @($websites | Where-Object { $_ }))
    Wait-Text $text
    Close-App
    $all = @($arrived.ToArray() | Sort-Object -Unique)
    @{ listed = @($all | Where-Object { $_.StartsWith('5191') }); other = @($all | Where-Object { $_.StartsWith('5192') }) }
}

$everything = 'tests/leaks', 'Tried everything. Hello, the page that stayed! Files: given refused refused refused refused.'

Test 'a page reaches no website when the app lists none' {
    $got = Get-Arrived @everything
    if ($got.listed -or $got.other) { throw "these got out: $($got.listed + $got.other)" }
}

Test 'a page reaches the websites that the app lists, and no others' {
    $got = Get-Arrived @everything 'http://127.0.0.1:5191', 'ws://127.0.0.1:5191'
    foreach ($name in 'fetch', 'image', 'script', 'style', 'frame', 'websocket', 'worker-file-fetch', 'to/fetch') {
        if ($got.listed -notcontains "5191 /$name") { throw "$name did not reach the listed website, only $($got.listed)" }
    }
    # Chromium has no rule for these two, see `win/rules.c`.
    $known = '^5192 (/speculation|/worker-(file|shared|service)-\w+|connection|)$'
    $out = @($got.other | Where-Object { $_ -notmatch $known })
    if ($out) { throw "these got out: $out" }
}

Test "a dev server's page reaches its own server, and no other" {
    $got = Get-Arrived 'http://127.0.0.1:5191/' 'The page is ready'
    foreach ($name in 'own-socket', 'own-fetch') { if ($got.listed -notcontains "5191 /$name") { throw "$name did not arrive, only $($got.listed)" } }
    if ($got.other) { throw "these got out: $($got.other)" }
}

# An update can change the list while a window of the old version is open. Both cannot use the same browser.
Test 'a window with other websites waits until the older window has closed' {
    Open-App $attacked $repo 'tests/leaks'
    Wait-Text $everything[1]
    $old = $app
    Open-App $attacked $repo 'tests/leaks', 'http://127.0.0.1:5191'
    Start-Sleep 1
    if ($app.HasExited) { throw 'the second window gave up' }
    $null = $old.CloseMainWindow()
    if (-not $old.WaitForExit(10000)) { $old.Kill(); throw 'the older window did not close' }
    Wait-Text $everything[1] 60 # on a busy computer, the old browser takes its time to end
    Close-App
}

foreach ($listener in $sites) { $listener.Stop() }
