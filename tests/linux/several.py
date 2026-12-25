"""An app with more than one window, in both front ends. The tests next to `examples/windows` do what a person does in them."""
import os
import time
from pathlib import Path

import driver
from driver import brightness, build, click, open_app, run as shell, test, wait_for, wait_text, windows


def run():
    for kind in "native", "webview":
        program = build(f"windows.{kind}.main")

        def find(title):
            return next(iter(shell("xdotool", "search", "--onlyvisible", "--name", f"^{title}$").split()), None)

        def size(window):
            lines = shell("xdotool", "getwindowgeometry", "--shell", window).splitlines()
            return tuple(int(line.split("=")[1]) for line in lines if line.startswith(("WIDTH", "HEIGHT")))

        def second():
            (Path(os.environ["XDG_DATA_HOME"]) / "oxy-windows-example/window-settings.ini").unlink(missing_ok=True)
            open_app(program), wait_text("Hello, Ann!")
            click("Settings")
            settings = wait_for("the settings window", lambda: find("Settings"))
            wait_text("Done")
            shell("xdotool", "windowsize", settings, "200", "150"), shell("xdotool", "windowsize", find("Windows"), "250", "200")
            wait_for("the smallest size of the settings", lambda: size(settings) == (300, 240), 5)
            wait_for("a small first window, which has no smallest size", lambda: size(find("Windows"))[0] < 300, 5)
            shell("xdotool", "windowsize", settings, "430", "340")
            wait_for("the new size", lambda: size(settings) == (430, 340))
            time.sleep(0.5)  # X11 knows the new size a moment before GTK does
            shell("wmctrl", "-i", "-c", settings)
            wait_for("the settings window to close", lambda: not find("Settings"))
            wait_text("Hello, Ann!")
            click("Settings")
            settings = wait_for("the settings window again", lambda: find("Settings"))
            if kind == "webview":  # `pkg/ui` gives no way to do this on Linux
                wait_for(f"the old size, and it is {size(settings)}", lambda: size(settings) == (430, 340), 5)
            shell("wmctrl", "-i", "-c", find("Windows"))
            if driver.app.wait(10) != 0:
                raise Exception(f"the app ended with exit code {driver.app.returncode}")

        def colors():
            open_app(program), wait_text("Hello, Ann!")
            click("Settings")
            settings = wait_for("the settings window", lambda: find("Settings"))
            for choice in "Light", "Dark", "Light":
                click(choice)
                for window in find("Windows"), settings:
                    wait_for(f"a window that is {choice}", lambda: (brightness(window) > 0.5) == (choice == "Light"), 10)

        test(f"an app is light or dark, as somebody chooses in its settings ({kind})", colors)
        test(f"a second window closes alone, comes back, and ends with the app ({kind})", second)
