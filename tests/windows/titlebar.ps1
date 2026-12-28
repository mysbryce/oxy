# A window that draws its own title bar, in both front ends.
Add-Type -AssemblyName System.Drawing, System.Windows.Forms
Add-Type -TypeDefinition @'
using System; using System.Runtime.InteropServices;
public static class Frame {
    [StructLayout(LayoutKind.Sequential)] public struct Point { public int X, Y; }
    [StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; }
    [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr window, out Rect r);
    [DllImport("user32.dll")] static extern bool ClientToScreen(IntPtr window, ref Point p);
    [DllImport("user32.dll")] static extern IntPtr WindowFromPoint(Point p);
    [DllImport("user32.dll")] static extern IntPtr SendMessage(IntPtr window, uint message, IntPtr w, IntPtr l);
    [DllImport("user32.dll", CharSet = CharSet.Unicode, EntryPoint = "SendMessageW")] static extern IntPtr SendText(IntPtr window, uint message, IntPtr w, string l);
    // What Windows says to a window when the computer becomes light or dark: WM_SETTINGCHANGE.
    public static void ChangeColors(IntPtr window) { SendText(window, 0x1A, IntPtr.Zero, "ImmersiveColorSet"); }
    [DllImport("user32.dll")] public static extern bool SetWindowPos(IntPtr window, IntPtr after, int x, int y, int width, int height, uint flags);
    [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr window, int how);
    [DllImport("user32.dll")] public static extern bool IsZoomed(IntPtr window);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr window);
    public static Point Size(IntPtr window) { Rect r; GetClientRect(window, out r); return new Point { X = r.Right, Y = r.Bottom }; }
    public static Point OnScreen(IntPtr window, int x, int y) { var p = new Point { X = x, Y = y }; ClientToScreen(window, ref p); return p; }
    // What the mouse would do at this place, from WM_NCHITTEST. The window must be in front.
    public static int Part(IntPtr window, int x, int y) {
        var p = OnScreen(window, x, y);
        return (int)SendMessage(WindowFromPoint(p), 0x84, IntPtr.Zero, (IntPtr)((p.Y << 16) | (p.X & 0xFFFF)));
    }
}
'@

# Puts the app's window in front of all others, or back. The person's own window keeps the keyboard.
function Set-Front($front) { $null = [Frame]::SetWindowPos($app.MainWindowHandle, [IntPtr]$(if ($front) { -1 } else { -2 }), 0, 0, 0, 0, 0x13) }

# Waits until the screen has the right color at a place in the window, with a green window right behind it.
function Wait-Color($what, $x, $y, $is_right) {
    $window = $app.MainWindowHandle
    $green = New-Object Windows.Forms.Form -Property @{ FormBorderStyle = 'None'; ShowInTaskbar = $false; BackColor = [Drawing.Color]::FromArgb(0, 192, 64) }
    try {
        $null = [Frame]::ShowWindow($green.Handle, 4) # without activating it
        Set-Front $true
        $corner = [Frame]::OnScreen($window, 0, 0); $size = [Frame]::Size($window)
        $null = [Frame]::SetWindowPos($green.Handle, $window, $corner.X, $corner.Y, $size.X, $size.Y, 0x50)
        $picture = New-Object Drawing.Bitmap 1, 1
        $draw = [Drawing.Graphics]::FromImage($picture)
        $null = Wait-For $what {
            [Windows.Forms.Application]::DoEvents()
            $draw.CopyFromScreen($corner.X + $x, $corner.Y + $y, 0, 0, $picture.Size)
            & $is_right $picture.GetPixel(0, 0)
        } 5
    } finally {
        Set-Front $false
        $green.Close()
    }
}

foreach ($kind in 'native', 'webview') {
    $exe = Build-App "titlebar.$kind.main"

    Test "an app draws its own title bar ($kind)" {
        Open-App $exe
        $null = Find-Control ([Windows.Automation.ControlType]::Button) 'Close'
        Set-Front $true
        $window = $app.MainWindowHandle; $right = [Frame]::Size($window).X
        $null = Wait-For 'the header to move the window' { [Frame]::Part($window, 200, 20) -eq 2 }
        if ([Frame]::Part($window, ($right - 20), 20) -eq 2) { throw 'the close button moves the window' }
        if ([Frame]::Part($window, 200, 100) -eq 2) { throw 'the text below the header moves the window' }
        foreach ($edge in @('top', 200, 1, 12), @('left', -3, 100, 10), @('top right', ($right - 2), 1, 14)) {
            $part = [Frame]::Part($window, $edge[1], $edge[2])
            if ($part -ne $edge[3]) { throw "the $($edge[0]) edge does not resize the window: $part" }
        }
        Push-Button 'Maximize'; $null = Wait-For 'the window to fill the screen' { [Frame]::IsZoomed($window) }
        Push-Button 'Restore'; $null = Wait-For 'the old size' { -not [Frame]::IsZoomed($window) }
        Push-Button 'Minimize'; $null = Wait-For 'the window to hide' { [Frame]::IsIconic($window) }
        $null = [Frame]::ShowWindow($window, 4)
        Push-Button 'Close'
        if (-not $app.WaitForExit(10000)) { throw 'the close button does not close the window' }
        if ($app.ExitCode -ne 0) { throw "the app closed with exit code $($app.ExitCode)" }
        # A window that filled the screen when it closed does so again, and the app hears of it.
        Open-App $exe
        Push-Button 'Maximize'; $null = Find-Control ([Windows.Automation.ControlType]::Button) 'Restore'
        Push-Button 'Close'; if (-not $app.WaitForExit(10000)) { throw 'the large window does not close' }
        Open-App $exe
        Push-Button 'Restore'; $null = Find-Control ([Windows.Automation.ControlType]::Button) 'Maximize'
        if ([Frame]::IsZoomed($app.MainWindowHandle)) { throw 'the window still fills the screen' }
        Close-App
    }

    Test "a transparent window shows what is behind it ($kind)" {
        Open-App $exe
        $null = Find-Control ([Windows.Automation.ControlType]::Button) 'Close'
        $strip = [Frame]::Size($app.MainWindowHandle).Y - 20
        Wait-Color 'green in the empty strip' 200 $strip { param($c) $c.R -lt 5 -and $c.G -gt 180 }
        [Frame]::ChangeColors($app.MainWindowHandle)
        Wait-Color 'green after the colors changed' 200 $strip { param($c) $c.R -lt 5 -and $c.G -gt 180 }
        Wait-Color 'no green in the header' 200 20 { param($c) [Math]::Abs($c.G - $c.R) -lt 40 } # grey, in a light window and in a dark one
        Close-App
    }
}
