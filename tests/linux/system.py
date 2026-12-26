"""What an app asks of the system besides dialogs and notifications, in both front ends."""
import os
import re
import subprocess
import time
from pathlib import Path

from driver import ROOT, build, click, close_app, open_app, run as shell, temp, test, wait_for, wait_text


def handler():
    """A program that writes down what the system asks it to open, chosen for web pages and folders."""
    opened, script = temp / "opened.txt", temp / "opener.sh"
    script.write_text(f'#!/bin/sh\necho "$1" >> "{opened}"\n')
    script.chmod(0o755)
    programs, config = Path(os.environ["XDG_DATA_HOME"]) / "applications", temp / "config"
    programs.mkdir(parents=True, exist_ok=True), config.mkdir(exist_ok=True)
    (programs / "opener.desktop").write_text(f"[Desktop Entry]\nType=Application\nName=Opener\nExec={script} %u\n")
    (config / "mimeapps.list").write_text("[Default Applications]\nx-scheme-handler/https=opener.desktop\ninode/directory=opener.desktop\n")
    return opened, config


def run():
    opened, config = handler()
    data = Path(os.environ["XDG_DATA_HOME"]) / "oxy-desktop-example"
    for kind in "native", "webview":
        program = build(f"desktop.{kind}.main")

        def start():
            open_app(program, XDG_CONFIG_HOME=str(config)), wait_text("Nothing yet.")

        def press():
            shell("xdotool", "key", "ctrl+shift+F9")

        def shortcut():
            for name in "settings.json", "app.log":
                (data / name).unlink(missing_ok=True)
            start()
            other = subprocess.Popen(["xmessage", "in front"])
            try:
                front = wait_for("another program", lambda: shell("xdotool", "search", "--onlyvisible", "--class", "xmessage").split())
                shell("xdotool", "windowactivate", "--sync", front[-1], "windowmove", front[-1], "0", "0")
                press(), wait_text("Pressed: 1")
                shell("xdotool", "key", "Num_Lock")
                shell("xdotool", "keydown", "ctrl+shift+F9"), time.sleep(1.5), shell("xdotool", "keyup", "ctrl+shift+F9")
                wait_text("Pressed: 2")
                shell("xdotool", "key", "Num_Lock")
            finally:
                other.kill(), other.wait()
            close_app()
            start(), press(), wait_text("Pressed: 3"), close_app()
            log = (data / "app.log").read_text().splitlines()
            if len(log) != 2 or not re.fullmatch(r"\d{4}-\d\d-\d\d \d\d:\d\d:\d\d The app started\.", log[0]):
                raise Exception(f"the log has {log}")

        def clipboard():
            start()
            click("Copy"), wait_text("Copied.")
            wait_for("the text", lambda: shell("timeout", "3", "xclip", "-selection", "clipboard", "-o") == "Hello from Oxy")
            subprocess.run(["xclip", "-selection", "clipboard"], input="from outside", text=True, stdout=subprocess.DEVNULL, check=True)
            click("Paste"), wait_text("Pasted: from outside")
            close_app()

        def autostart():
            entry = config / "autostart/oxy-desktop-example.desktop"
            start()
            click("Autostart"), wait_text("Starts with the computer")
            if f'Exec="{program}"' not in entry.read_text().splitlines():
                raise Exception(f"the file has {entry.read_text()}")
            click("Autostart"), wait_text("Does not start")
            if entry.exists():
                raise Exception("it still starts")
            close_app()

        def secrets():
            if kind == "native":  # WebKitGTK's sandbox does not start with this address
                open_app(program, DBUS_SESSION_BUS_ADDRESS="unix:path=/nowhere"), wait_text("Nothing yet.")
                click("Keep"), wait_text("NoKeyring")
                close_app()
            keyring = subprocess.Popen(["gnome-keyring-daemon", "--foreground", "--unlock", "--components=secrets"], stdin=subprocess.PIPE, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            try:
                keyring.stdin.write(b"for the test"), keyring.stdin.close()
                wait_for("the keyring", lambda: "org.freedesktop.secrets" in shell("dbus-send", "--session", "--print-reply", "--dest=org.freedesktop.DBus", "/", "org.freedesktop.DBus.ListNames"))
                start()
                click("Look"), wait_text("There is no token")
                click("Keep"), wait_text("The token is safe")
                close_app()
                start()
                click("Look"), wait_text("The token has 7 letters")
                click("Forget"), wait_text("The token is gone")
                click("Look"), wait_text("There is no token")
                close_app()
            finally:
                keyring.kill(), keyring.wait()

        def links():
            opened.write_text("")
            start()
            click("Link"), wait_text("The browser has it")
            wait_for("the link", lambda: opened.read_text().strip() == "https://blood-lang.org/?from=oxy")
            click("Show"), wait_text("The folder is open")
            wait_for("the folder", lambda: opened.read_text().strip().endswith(str(ROOT / "examples")))
            # No file manager is here to answer. So this looks at what the app asks for, and then the folder opens.
            page = ROOT / "examples/desktop/webview/page"
            heard = temp / "bus.txt"
            with heard.open("w") as out:
                bus = subprocess.Popen(["dbus-monitor", "--session", "interface='org.freedesktop.FileManager1'"], stdout=out)
            try:
                wait_for("the monitor", lambda: heard.read_text())
                click("Reveal"), wait_text("The file is selected")
                wait_for("the question to the file manager", lambda: f'string "{(page / "index.html").as_uri()}"' in heard.read_text())
            finally:
                bus.kill(), bus.wait()
            wait_for("the folder of the file", lambda: opened.read_text().strip().endswith(str(page)))
            close_app()

        test(f"a shortcut works while another program is in front, and the app remembers it ({kind})", shortcut)
        test(f"text goes to the clipboard and comes back ({kind})", clipboard)
        test(f"the app can start with the computer ({kind})", autostart)
        test(f"a token stays in the keyring until the app deletes it ({kind})", secrets)
        test(f"a link and a folder open in the program for them ({kind})", links)
