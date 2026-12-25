# Files that somebody opens with an app or drops on its window, in both front ends.
Add-Type -Namespace Files -Name Api -MemberDefinition '
[StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; }
[DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr window, out Rect r);
[DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr window, IntPtr after, int x, int y, int width, int height, uint flags);
[DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
[DllImport("user32.dll")] public static extern void mouse_event(uint flags, int x, int y, uint data, UIntPtr extra);'

$folder = Join-Path $env:TEMP "oxy-tests-files-$PID"
$null = New-Item -ItemType Directory -Force $folder
foreach ($name in 'first note.txt', "caf$([char]0xE9) $([char]0xE01).txt", 'third.txt') { Set-Content "$folder\$name" 'text' }

# A small window that gives the files to whatever the mouse lets go on, as the file manager does.
$source = @'
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$form = New-Object Windows.Forms.Form -Property @{ Text = 'oxy-drag'; TopMost = $true; StartPosition = 'Manual'; Left = 0; Top = 0; Width = 200; Height = 200; FormBorderStyle = 'None' }
$files = $env:OXY_DRAG.Split('|')
$form.add_MouseDown({ $null = $form.DoDragDrop((New-Object Windows.Forms.DataObject ([Windows.Forms.DataFormats]::FileDrop), $files), 'Copy') })
$form.ShowDialog()
'@

# A page that names files itself: with the app's message, and with what `script.blood` sends after a drop.
$null = New-Item -ItemType Directory -Force "$folder\attack\examples\desktop\webview\page"
[IO.File]::WriteAllText("$folder\attack\examples\desktop\webview\page\index.html", @'
<!doctype html><p id="a"></p><p id="b"></p>
<script>
  oxy.onState((state) => a.textContent = state.text);
  oxy.send({ Given: "C:/secret" }).then(() => "accepted", (error) => error.message).then((said) => {
    try { chrome.webview.postMessageWithAdditionalObjects("oxy.files", [new File(["text"], "C:/secret")]); } catch {}
    try { chrome.webview.postMessageWithAdditionalObjects("oxy.files", []); } catch {}
    chrome.webview.postMessage("oxy.files");
    setTimeout(() => b.textContent = `The page hears: ${said}`, 1000);
  });
</script>
'@)
Test 'a page cannot name a file itself' {
    Open-App (Build-App desktop.webview.main) "$folder\attack"
    Wait-Text 'The page hears: Only the system sends this message.'
    Wait-Text 'Nothing yet.'
    Close-App
}

foreach ($kind in 'native', 'webview') {
    $exe = Build-App "desktop.$kind.main"

    Test "a file opens with the app, and an open app gets the next ones ($kind)" {
        Open-App $exe $repo "`"$folder\first note.txt`""
        Wait-Text 'Given: first note.txt'
        # From another folder, without the whole path, and two at once.
        $again = Start-Process $exe -WorkingDirectory $folder -NoNewWindow -PassThru -ArgumentList '"no such file.txt"', 'third.txt', "`"caf$([char]0xE9) $([char]0xE01).txt`""
        $null = $again.Handle
        if (-not $again.WaitForExit(10000)) { $again.Kill(); throw 'the second start kept running' }
        Wait-Text "Given: caf$([char]0xE9) $([char]0xE01).txt"
        Close-App
    }

    if (-not $env:CI) { Write-Host "skip  a file dropped on the window ($kind): it needs the mouse"; continue }
    Test "a file dropped on the window comes to the app ($kind)" {
        Open-App $exe
        Wait-Text 'Nothing yet.'
        $env:OXY_DRAG = "$folder\first note.txt|$folder\third.txt"
        $drag = Start-Process powershell -PassThru -NoNewWindow -ArgumentList '-NoProfile', '-Sta', '-EncodedCommand', ([Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes($source)))
        try {
            $null = Wait-For 'the window with the files' { $drag.Refresh(); $drag.MainWindowTitle -eq 'oxy-drag' }
            $null = [Files.Api]::SetWindowPos($app.MainWindowHandle, [IntPtr](-1), 260, 20, 0, 0, 0x11) # in front, with the same size
            $r = New-Object Files.Api+Rect
            $null = [Files.Api]::GetWindowRect($app.MainWindowHandle, [ref]$r)
            $null = [Files.Api]::SetCursorPos(100, 100)
            Start-Sleep -Milliseconds 300
            [Files.Api]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero)
            foreach ($i in 1..12) {
                Start-Sleep -Milliseconds 80
                $null = [Files.Api]::SetCursorPos(100 + (($r.Left + $r.Right) / 2 - 100) * $i / 12, 100 + (($r.Top + $r.Bottom) / 2 - 100) * $i / 12)
            }
            Start-Sleep -Milliseconds 500
            [Files.Api]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero)
            Wait-Text 'Given: third.txt'
        } finally { if (-not $drag.HasExited) { $drag.Kill() }; $env:OXY_DRAG = $null }
        Close-App
    }
}
Remove-Item -Recurse -Force $folder
