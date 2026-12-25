"""The menu bar, the menu at the mouse and the tray icon, in both front ends. The tray is the one of Xfce."""
import glob
import os
import re
import subprocess
import time

import driver
from driver import ROOT, build, click, click_at, close_app, open_app, plain, run as shell, temp, test, wait_for, wait_text, windows, words

PANEL = """<?xml version="1.0" encoding="UTF-8"?>
<channel name="xfce4-panel" version="1.0">
  <property name="configver" type="int" value="2"/>
  <property name="panels" type="array">
    <value type="int" value="1"/>
    <property name="panel-1" type="empty">
      <property name="position" type="string" value="p=10;x=0;y=0"/>
      <property name="length" type="uint" value="100"/>
      <property name="size" type="uint" value="32"/>
      <property name="plugin-ids" type="array"><value type="int" value="1"/></property>
    </property>
  </property>
  <property name="plugins" type="empty">
    <property name="plugin-1" type="string" value="systray"/>
  </property>
</channel>
"""


def menus():
    """The open menus. Each is a window of its own, which no window manager has put a frame around."""
    for line in shell("xwininfo", "-root", "-children").splitlines():
        window = re.match(r"\s+(0x[0-9a-f]+) .*?(\d+)x(\d+)\+", line)
        if not window or int(window[2]) < 60 or int(window[2]) > 400 or int(window[3]) < 25:
            continue
        about = shell("xwininfo", "-id", window[1])
        if "IsViewable" in about and "Override Redirect State: yes" in about:
            yield window[1]


def choose(text, closes=True):
    """Clicks a line of an open menu.
    On a busy computer, a menu can be there before it takes clicks, so one that stays open gets another click."""
    seen = []

    def find():
        seen.clear()
        for window in menus():
            seen.extend((window, *word) for word in words(window, light_text=False))
        return next((w for w in seen if plain(w[1]) == plain(text)), None)

    try:
        window, _, x, y = wait_for(f"'{text}' in a menu", find)
    except Exception as error:
        raise Exception(f"{error}, but the menus show '{' '.join(word for _, word, _, _ in seen)}'") from None
    for _ in range(4):
        shell("xdotool", "mousemove", "--window", window, str(x), str(y), "sleep", "0.3", "click", "1", "sleep", "0.3")
        end = time.time() + 3
        while closes and time.time() < end and "IsViewable" in shell("xwininfo", "-id", window):
            time.sleep(0.1)
        if not closes or "IsViewable" not in shell("xwininfo", "-id", window):
            return


def open_bar():
    """The bar is above the page, and its first word is at the left. While the last menu still closes, GTK takes a click only for that."""
    for _ in range(4):
        click_at(30, 12)
        end = time.time() + 3
        while time.time() < end:
            if any(menus()):
                return
            time.sleep(0.1)


def choose_in_bar(text, result):
    """On a busy computer, GTK can take the click for one beside the menu, which only closes it. A person tries again then."""
    for more in 2, 1, 0:
        open_bar(), choose(text)
        try:
            return wait_text(result)
        except Exception:
            if not more:
                raise


def icons():
    """What the tray says it has."""
    return shell("dbus-send", "--session", "--print-reply", "--dest=org.kde.StatusNotifierWatcher", "/StatusNotifierWatcher",
                 "org.freedesktop.DBus.Properties.Get", "string:org.kde.StatusNotifierWatcher", "string:RegisteredStatusNotifierItems").count("/StatusNotifierItem")


def start_tray():
    config = temp / "panel"
    folder = config / "xfce4/xfconf/xfce-perchannel-xml"
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "xfce4-panel.xml").write_text(PANEL)
    options = {"env": os.environ | {"XDG_CONFIG_HOME": str(config)}, "stdout": subprocess.DEVNULL, "stderr": open(temp / "panel.txt", "w")}
    settings = subprocess.Popen(glob.glob("/usr/lib/*/xfce4/xfconf/xfconfd"), **options)
    wait_for("Xfce's settings", lambda: "org.xfce.Xfconf" in shell("dbus-send", "--session", "--print-reply", "--dest=org.freedesktop.DBus", "/", "org.freedesktop.DBus.ListNames"))
    return subprocess.Popen(["xfce4-panel", "--disable-wm-check"], **options), settings


def stop(programs):
    for program in programs:
        program.kill(), program.wait()


def click_icon():
    """Clicks the only icon in the panel, which is at its left end."""
    panel = wait_for("the panel", lambda: shell("xdotool", "search", "--onlyvisible", "--class", "xfce4-panel").split())[-1]
    shell("xdotool", "mousemove", "--window", panel, "25", "16", "sleep", "0.2", "click", "1", "sleep", "0.5")


def run():
    for kind in "native", "webview":
        program = build(f"desktop.{kind}.main")

        def start():
            open_app(program), wait_text("Nothing yet.")

        def bar():
            start()
            if kind == "native":
                click("Bar"), wait_text("NoMenu")
                return close_app()
            click("Bar"), wait_text("The window has a menu bar")
            choose_in_bar("Wave", "Somebody waved")
            choose_in_bar("Loud", "It is loud")
            choose_in_bar("Loud", "It is quiet")
            open_bar(), choose("More", closes=False), choose("Leave")
            if driver.app.wait(10) != 0:
                raise Exception(f"the app ended with exit code {driver.app.returncode}")

        def mouse():
            start()
            click("Menu")
            if kind == "native":
                wait_text("NoMenu")
                return close_app()
            choose("Wave"), wait_text("Somebody waved")
            click("Menu"), choose("More", closes=False), choose("Leave")
            if driver.app.wait(10) != 0:
                raise Exception(f"the app ended with exit code {driver.app.returncode}")

        def tray():
            start()
            click("Tray"), wait_text("NoTray")
            running = start_tray()
            try:
                wait_for("the icon in a tray that starts later", lambda: icons() == 1)
                click("Tray"), wait_text("The tray has an icon")
                click_icon(), choose("Wave"), wait_text("Somebody waved")
                click_icon(), choose("Loud"), wait_text("It is loud")
                if kind == "native":
                    close_app()  # it has no way to hide its window yet
                else:
                    window = windows()[-1]

                    def hide():
                        shell("wmctrl", "-i", "-c", window), wait_for("the window to hide", lambda: not windows())

                    for _ in range(2):
                        hide(), click_icon(), choose("Window"), wait_for("the window to come back", windows), wait_text("Here again")
                    hide()
                    if subprocess.run([program], cwd=ROOT, timeout=15).returncode != 0:
                        raise Exception("the second start did not end well")
                    wait_for("the window to come back for the second start", windows)
                    # Without an icon, nobody could open the window again.
                    hide(), click_icon(), choose("More", closes=False), choose("icon")
                    wait_for("the window to come back without its icon", windows), wait_text("The icon has gone")
                    click("Tray"), wait_text("The tray has an icon"), wait_for("the icon again", lambda: icons() == 1)
                    hide(), stop(running)
                    wait_for("the window to come back without a tray", windows)
                    running = start_tray()
                    wait_for("the icon in the next tray", lambda: icons() == 1)
                    hide(), click_icon(), choose("More", closes=False), choose("Leave")
                    if driver.app.wait(10) != 0:
                        raise Exception(f"the app ended with exit code {driver.app.returncode}")
                wait_for("the icon to go", lambda: icons() == 0)
            except Exception as error:
                raise Exception(f"{error}; the panel said: {(temp / 'panel.txt').read_text()[-300:]}") from None
            finally:
                stop(running)

        test(f"a menu bar sends messages ({kind})", bar)
        test(f"a menu opens at the mouse ({kind})", mouse)
        test(f"an icon in the tray has a menu, and keeps the app when its window closes ({kind})", tray)
