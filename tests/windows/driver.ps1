# Builds, opens and uses the example apps through UI Automation. `tests/windows.ps1` loads this file.
# The mouse and keyboard stay free: nothing here moves the pointer or types for real.
Add-Type -AssemblyName UIAutomationClient, UIAutomationTypes
Add-Type -Namespace Win -Name Api -MemberDefinition '[DllImport("user32.dll", EntryPoint = "PostMessageW")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l); [DllImport("user32.dll")] public static extern bool ScreenToClient(IntPtr window, int[] point); [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr window, int[] point); [DllImport("user32.dll", EntryPoint = "SendMessageW")] public static extern IntPtr SendMessage(IntPtr window, uint message, IntPtr w, IntPtr l);'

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

function Build-App($entry) {
    $exe = Join-Path $temp "$entry.exe"
    if (Test-Path $exe) { return $exe }
    blood build $entry -o $exe | Out-Host
    if ($LASTEXITCODE -ne 0) { throw "blood build $entry failed" }
    $exe
}

# Repeats $check until it returns something.
function Wait-For($what, $check, $seconds = 20) {
    $until = (Get-Date).AddSeconds($seconds)
    while ((Get-Date) -lt $until) {
        $found = & $check
        if ($found) { return $found }
        Start-Sleep -Milliseconds 100
    }
    throw "waited $seconds s for $what"
}

function Open-App($exe, $folder = $repo, [string[]]$with) {
    $extra = if ($with) { @{ ArgumentList = $with } } else { @{} }
    $script:app = Start-Process $exe -WorkingDirectory $folder -NoNewWindow -PassThru @extra
    $null = $app.Handle # without this, ExitCode stays empty
    $null = Wait-For 'the window' {
        $app.Refresh()
        if ($app.HasExited) { throw "the app stopped with exit code $($app.ExitCode)" }
        $app.MainWindowHandle -ne 0
    }
}

function Find-All($type) {
    $kind = New-Object Windows.Automation.PropertyCondition ([Windows.Automation.AutomationElement]::ControlTypeProperty), $type
    # A window can be too busy to answer. Then nothing is found, and whoever waits asks again.
    try { [Windows.Automation.AutomationElement]::FromHandle($app.MainWindowHandle).FindAll('Descendants', $kind) } catch { }
}

function Wait-Text($want, $seconds = 20) {
    try {
        $null = Wait-For "'$want'" { $script:seen = (Find-All ([Windows.Automation.ControlType]::Text) | ForEach-Object { $_.Current.Name }) -join ''; $seen.Contains($want) } $seconds
    } catch { throw "$_, but the window shows '$seen'" }
}

function Push-Button($name) {
    $button = Find-Control ([Windows.Automation.ControlType]::Button) $name
    Start-Sleep -Milliseconds 500 # WebView2 shows a new page a moment before UI Automation can press something in it
    $button.GetCurrentPattern([Windows.Automation.InvokePattern]::Pattern).Invoke()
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
    # When a native window closes, Direct3D waits for its own threads. On a busy computer that has taken 20 s.
    if (-not $app.WaitForExit(60000)) { throw 'the app did not close in 60 s' }
    if ($app.ExitCode -ne 0) { throw "the app closed with exit code $($app.ExitCode)" }
}

# Tests that name the same thing in $alone wait for each other, also in other lanes of `lanes.ps1`. Those of the `installer`
# need a computer where people may install apps for themselves, and Windows Server does not let them by default.
function Test($name, $body, $alone) {
    if ($alone -eq 'installer' -and $env:OXY_NO_INSTALLER) { Write-Host "skip  $name"; return }
    $lock = New-Object Threading.Mutex $false, "oxy-tests-$alone"
    if ($alone) { try { $null = $lock.WaitOne() } catch [Threading.AbandonedMutexException] { } }
    $began = Get-Date
    try { & $body; Write-Host "ok    $name ($([int]((Get-Date) - $began).TotalSeconds) s)" }
    catch { Write-Host "FAIL  $name`: $_"; $script:failed++ }
    finally {
        if ($app -and -not $app.HasExited) { $app.Kill() }
        if ($alone) { $lock.ReleaseMutex() }
    }
}

Add-Type -AssemblyName System.Drawing
Add-Type -Namespace Look -Name Api -MemberDefinition '[StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; } [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr window, out Rect r); [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr window, IntPtr to, uint how);'

# How bright the lower left corner inside a window is, from 0 to 1, also when another window is over it.
function Get-Brightness($window) {
    $r = New-Object Look.Api+Rect
    $null = [Look.Api]::GetClientRect($window, [ref]$r)
    $picture = New-Object Drawing.Bitmap $r.Right, $r.Bottom
    $draw = [Drawing.Graphics]::FromImage($picture); $target = $draw.GetHdc()
    $null = [Look.Api]::PrintWindow($window, $target, 3)
    $draw.ReleaseHdc($target)
    $picture.GetPixel(6, ($r.Bottom - 6)).GetBrightness()
}
