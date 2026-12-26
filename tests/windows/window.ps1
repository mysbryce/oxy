# What every window does without any setup, in both front ends.
Add-Type -TypeDefinition @'
using System; using System.Text; using System.Runtime.InteropServices;
public static class Place {
    [StructLayout(LayoutKind.Sequential)] struct Rect { public int Left, Top, Right, Bottom; }
    [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr window, out Rect r);
    [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr window, out Rect r);
    [DllImport("user32.dll")] static extern int GetDpiForWindow(IntPtr window);
    [DllImport("user32.dll", EntryPoint = "GetWindowLongW")] static extern int GetWindowLong(IntPtr window, int which);
    // The size of its inside, in points.
    public static string Inside(IntPtr window) { Rect r; GetClientRect(window, out r); float dots = GetDpiForWindow(window) / 96f; return Math.Round(r.Right / dots) + " " + Math.Round(r.Bottom / dots); }
    public static bool CanResize(IntPtr window) { return (GetWindowLong(window, -16) & 0x50000) != 0; } // WS_THICKFRAME or WS_MAXIMIZEBOX
    public static bool IsOnTop(IntPtr window) { return (GetWindowLong(window, -20) & 8) != 0; }
    [DllImport("user32.dll")] public static extern bool MoveWindow(IntPtr window, int x, int y, int width, int height, bool paint);
    [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr window, int how);
    [DllImport("user32.dll")] public static extern bool IsZoomed(IntPtr window);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr window);
    delegate bool Each(IntPtr window, IntPtr l);
    [DllImport("user32.dll")] static extern bool EnumWindows(Each each, IntPtr l);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr window, StringBuilder text, int size);
    public static string Tools() {
        string found = "";
        EnumWindows((window, l) => { var text = new StringBuilder(200); GetWindowText(window, text, 200); if (text.ToString().StartsWith("DevTools")) found = text.ToString(); return true; }, IntPtr.Zero);
        return found;
    }
    [StructLayout(LayoutKind.Sequential)] struct Input { public int Size, Flags; public IntPtr Active, Focus, Capture, Menu, Move, Caret; public Rect At; }
    [DllImport("user32.dll")] static extern bool GetGUIThreadInfo(uint thread, ref Input input);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr window, IntPtr process);
    // Whether something inside the window has the keyboard, and not the window itself.
    public static bool PageHasKeyboard(IntPtr window) {
        var input = new Input(); input.Size = Marshal.SizeOf(input);
        return GetGUIThreadInfo(GetWindowThreadProcessId(window, IntPtr.Zero), ref input) && input.Focus != IntPtr.Zero && input.Focus != window;
    }
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr window, out uint process);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr window, StringBuilder text, int size);
    // Which kind of window is in front and has the keyboard. The log is public, so it has no titles.
    public static string Front() {
        uint process; var window = GetForegroundWindow(); var thread = GetWindowThreadProcessId(window, out process);
        var input = new Input(); input.Size = Marshal.SizeOf(input); GetGUIThreadInfo(thread, ref input);
        StringBuilder front = new StringBuilder(100), focus = new StringBuilder(100); GetClassName(window, front, 100); GetClassName(input.Focus, focus, 100);
        return front + " of process " + process + ", with the keyboard in " + focus;
    }
    public static string Of(IntPtr window) { Rect r; GetWindowRect(window, out r); return r.Left + " " + r.Top + " " + (r.Right - r.Left) + " " + (r.Bottom - r.Top); }
}
'@

foreach ($exe in (Build-App counter.native.main), (Build-App counter.webview.main)) {
    $kind = (Split-Path -Leaf $exe).Split('.')[1]
    $saved = "$env:LOCALAPPDATA\oxy-counter-example\window.ini"

    Test "an app opened again shows the window that is open ($kind)" {
        Open-App $exe
        Wait-Text 'Count: 0'; Push-Button Add; Wait-Text 'Count: 1'
        $null = [Place]::ShowWindow($app.MainWindowHandle, 6) # minimized
        $again = Start-Process $exe -WorkingDirectory $repo -NoNewWindow -PassThru
        $null = $again.Handle
        if (-not $again.WaitForExit(10000)) { $again.Kill(); throw 'the second start kept running' }
        if ($again.ExitCode -ne 0) { throw "the second start ended with exit code $($again.ExitCode)" }
        $null = Wait-For 'the open window to come back' { -not [Place]::IsIconic($app.MainWindowHandle) }
        Wait-Text 'Count: 1'
        Close-App
    }

    Test "a window has the smallest size, the fixed size and the place in front that its app asks for ($kind)" {
        foreach ($example in 'desktop', $kind, 'titlebar') {
            Open-App (Build-App $(if ($example -eq $kind) { "$kind.main" } else { "$example.$kind.main" }))
            $window = $app.MainWindowHandle
            if ($example -eq 'desktop') {
                $null = [Place]::MoveWindow($window, 60, 60, 100, 100, $true)
                if ([Place]::Inside($window) -ne '420 300') { throw "the smallest size is $([Place]::Inside($window))" }
            }
            if ($example -eq $kind) {
                $want = if ($kind -eq 'native') { '420 460' } else { '480 320' }
                if ([Place]::Inside($window) -ne $want) { throw "the fixed size is $([Place]::Inside($window))" }
            }
            # A native window is there a moment before Oxy can change it.
            $null = Wait-For "$example to be resizable: $($example -ne $kind), and in front of all others: $($example -eq 'titlebar')" {
                [Place]::CanResize($window) -eq ($example -ne $kind) -and [Place]::IsOnTop($window) -eq ($example -eq 'titlebar')
            } 5
            Close-App
        }
    }

    Test "the window comes back where it was ($kind)" {
        Remove-Item $saved -ErrorAction SilentlyContinue
        Open-App $exe; Wait-Text 'Count: 0'
        $null = [Place]::MoveWindow($app.MainWindowHandle, 120, 90, 500, 400, $true)
        $want = [Place]::Of($app.MainWindowHandle)
        Close-App
        Open-App $exe; Wait-Text 'Count: 0'
        $got = [Place]::Of($app.MainWindowHandle)
        if ($got -ne $want) { throw "it was at $want, and came back at $got" }
        $null = [Place]::ShowWindow($app.MainWindowHandle, 3) # maximized
        Close-App
        Open-App $exe; Wait-Text 'Count: 0'
        if (-not [Place]::IsZoomed($app.MainWindowHandle)) { throw 'it did not come back maximized' }
        $null = [Place]::ShowWindow($app.MainWindowHandle, 9) # as before that
        $got = [Place]::Of($app.MainWindowHandle)
        if ($got -ne $want) { throw "it was at $want before it was maximized, and came back at $got" }
        Close-App
        # A size on no screen, and a file that is not ours, must not hide the window.
        Set-Content $saved "[window]`r`nplace=00FF"
        Open-App $exe; Wait-Text 'Count: 0'; Close-App
        Remove-Item $saved
    }
}

Test 'people can type in the page without a click first' {
    Open-App (Build-App counter.webview.main)
    Wait-Text 'Count: 0'
    $null = Wait-For 'the page to get the keyboard' { [Place]::PageHasKeyboard($app.MainWindowHandle) } 5
    Close-App
}

# These need the real keyboard, so they run only on a computer that nobody uses.
if (-not $env:CI) { Write-Host 'skip  the developer tools: they need the keyboard'; return }

Add-Type -AssemblyName System.Windows.Forms
$attacked = Build-App attacked.main
Copy-Item "$repo\examples\webview\page" "$temp\page" -Recurse

function Push-F12 {
    # Windows' own explorer.exe can take the front for a moment, and would get the key.
    $null = Wait-For 'the window to stay in front' {
        $null = (New-Object -ComObject WScript.Shell).AppActivate($app.Id)
        Start-Sleep 1
        [Place]::GetForegroundWindow() -eq $app.MainWindowHandle
    }
    [Windows.Forms.SendKeys]::SendWait('{F12}')
}

Test 'F12 opens the developer tools while people make the app' {
    Open-App $attacked $repo 'examples/webview/page'
    Wait-Text 'Hello from Oxy'
    $null = Wait-For 'the developer tools' {
        Push-F12; Start-Sleep 3
        if (-not [Place]::Tools()) { Write-Host "note  F12 got lost. The app is process $($app.Id), and in front is $([Place]::Front())" }
        [Place]::Tools()
    }
    $app.Kill(); $app.WaitForExit()
    $null = Wait-For 'the developer tools to close' { -not [Place]::Tools() }
}

Test 'F12 does nothing in a built app' {
    Open-App $attacked $repo 'app:page'
    Wait-Text 'Hello from Oxy'
    Push-F12
    Start-Sleep 3
    if ([Place]::Tools()) { throw "it opened '$([Place]::Tools())'" }
    Close-App
}
