"""What a webview window does without any setup. `pkg/ui` does not let a native one do this on Linux yet."""
import os
import shutil
import subprocess
from pathlib import Path

import driver
from driver import ROOT, build, click, close_app, open_app, plain, run as shell, temp, test, wait_for, wait_text, windows, words


def size():
    lines = shell("xdotool", "getwindowgeometry", "--shell", windows()[-1]).splitlines()
    return tuple(int(line.split("=")[1]) for line in lines if line.startswith(("WIDTH", "HEIGHT")))


def run():
    program = build("counter.webview.main")
    saved = Path(os.environ.get("XDG_DATA_HOME") or Path.home() / ".local/share") / "oxy-counter-example/window.ini"

    def again():
        open_app(program)
        wait_text("Count: 0"), click("Add"), wait_text("Count: 1")
        shell("xdotool", "windowminimize", windows()[-1])
        wait_for("the window to go away", lambda: not windows())
        second = subprocess.run([program], cwd=ROOT, timeout=15)
        if second.returncode != 0:
            raise Exception(f"the second start ended with exit code {second.returncode}")
        wait_for("the open window to come back", windows)
        wait_text("Count: 1")
        close_app()

    def place():
        saved.unlink(missing_ok=True)
        open_app(program), wait_text("Count: 0")
        shell("xdotool", "windowsize", windows()[-1], "520", "410")
        wait_for("the new size", lambda: size() == (520, 410))
        close_app()
        open_app(program), wait_text("Count: 0")
        wait_for(f"the old size, and it is {size()}", lambda: size() == (520, 410), 5)
        shell("wmctrl", "-i", "-r", windows()[-1], "-b", "add,maximized_vert,maximized_horz")
        wait_for("a large window", lambda: size()[0] > 1100)
        close_app()
        open_app(program), wait_text("Count: 0")
        wait_for(f"a large window again, and it is {size()}", lambda: size()[0] > 1100, 5)
        close_app()
        saved.write_text("not ours")
        open_app(program), wait_text("Count: 0"), close_app()
        saved.unlink()

    def limits():
        for kind in "webview", "native":
            open_app(build(f"desktop.{kind}.main")), wait_text("Nothing yet.")
            shell("xdotool", "windowsize", windows()[-1], "200", "150")
            wait_for(f"the smallest size of {kind}, and it is {size()}", lambda: size() == (420, 300), 5)
            close_app()
        open_app(build("webview.main")), wait_text("Greet")
        hints = shell("xprop", "-id", windows()[-1], "WM_NORMAL_HINTS")
        if size() != (480, 320) or hints.count("480 by 320") != 2:
            raise Exception(f"the fixed size is {size()}: {hints}")
        close_app()

    test("a window has the smallest size and the fixed size that its app asks for", limits)
    test("an app opened again shows the window that is open", again)
    test("the window comes back as large as it was", place)

    attacked = build("attacked.main")
    shutil.copytree(ROOT / "examples/webview/page", temp / "page")

    def tools(page, offered):
        open_app(attacked, arguments=(page,))
        wait_text("Hello from Oxy")
        shell("xdotool", "mousemove", "--window", windows()[-1], "20", "20", "click", "3")

        def menu():
            seen = [plain(word) for word, _, _ in words(windows()[0], light_text=False)]  # the menu is a window of its own
            return seen if plain("Reload") in seen else None

        seen = wait_for("the menu of the page", menu)
        if (plain("Inspect") in seen) != offered:
            raise Exception(f"'Inspect Element' is {'missing' if offered else 'in the menu'}: {' '.join(seen)}")
        driver.app.kill(), driver.app.wait()

    test("people can look into a page while they make the app", lambda: tools("examples/webview/page", True))
    test("nobody can look into the page of a built app", lambda: tools("app:page", False))
