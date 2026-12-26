"""A window that draws its own title bar. Only the webview: a native app keeps the system's title bar on Linux."""
import re
import time

from driver import app_window, build, click_at, drag, open_app, run as shell, screen_color, test, wait_for, wait_text


def place():
    """The window's place and size on the screen, without the shadow that GTK draws."""
    lines = shell("xwininfo", "-id", app_window()).splitlines()
    number = lambda name: int(next(line for line in lines if name in line).split()[-1])
    shadow = [int(n) for n in re.findall(r"\d+", shell("xprop", "-id", app_window(), "-notype", "_GTK_FRAME_EXTENTS"))]
    left, _, top, _ = shadow or [0, 0, 0, 0]  # GTK draws no shadow when the window manager does not know about it
    return number("Absolute upper-left X") + left, number("Absolute upper-left Y") + top, left, top


def run():
    program = build("titlebar.webview.main")

    def title_bar():
        app = open_app(program)
        wait_text("Title bar")
        x, y, left, top = place()
        if "_NET_WM_NAME" in shell("xprop", "-id", app_window(), "_MOTIF_WM_HINTS"):
            raise Exception("the system still draws a title bar")
        drag(left + 200, top + 20, 90, 60)
        wait_for("the header to move the window", lambda: place()[:2] == (x + 90, y + 60))
        drag(left + 200, top + 100, 50, 50)
        if place()[:2] != (x + 90, y + 60):
            raise Exception("the text below the header moves the window")

        maximized = lambda: "MAXIMIZED" in shell("xprop", "-id", app_window(), "_NET_WM_STATE")
        click_at(left + 480 - 69, top + 20), wait_for("the window to fill the screen", maximized)

        def restored():
            click_at(1200 - 69, 20)  # the page can still have the old size, and then the button is not there yet
            time.sleep(1)
            return not maximized()

        wait_for("the old size", restored)
        _, _, left, top = place()
        click_at(left + 480 - 23, top + 20)
        wait_for("the close button to close the window", lambda: app.poll() is not None)
        if app.returncode != 0:
            raise Exception(f"the app ended with exit code {app.returncode}")

    def transparent():
        open_app(program)
        wait_text("Title bar")
        x, y, _, _ = place()
        behind = screen_color(5, 5)
        wait_for("the screen's color in the empty strip", lambda: screen_color(x + 200, y + 240) == behind)
        if screen_color(x + 200, y + 20) == behind:
            raise Exception("the header is see-through")

    test("an app draws its own title bar (webview)", title_bar)
    test("a transparent window shows what is behind it (webview)", transparent)
