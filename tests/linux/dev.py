"""`oxy dev`: a new page comes into the open window, new Blood code opens the app again, and the app closes with `oxy`.

shortcut: no native app, because Blood 0.0.23 cannot build a downloaded `ui` on Linux (blood#229), add it when Blood can
"""
import os
import signal
import subprocess
import time

import driver
from command import from_copy, prepare
from driver import click, close_app, run as shell, temp, test, wait_for, wait_text

APP = temp / "live-web"
SIDE = APP / "src-oxy"
STATE = SIDE / "state/state.blood"
LOG = temp / "live.txt"


def change(file, old, new):
    text = file.read_text()
    if old not in text:
        raise Exception(f"{file} has no {old!r}")
    file.write_text(text.replace(old, new))


class Window:
    """The app that `oxy dev` runs now. `oxy` waits for it, and not this program."""

    def __init__(self, pid):
        self.pid = pid

    def poll(self):
        try:
            state = open(f"/proc/{self.pid}/stat").read().rsplit(")", 1)[1].split()[0]
        except OSError:
            return 0
        return 0 if state == "Z" else None # nobody has asked for its exit code yet

    def wait(self, timeout=10):
        wait_for("the window to close", lambda: self.poll() is not None, timeout)
        return 0

    def kill(self):
        os.kill(self.pid, signal.SIGKILL)

    returncode = property(poll)


def run():
    oxy, _ = prepare()
    subprocess.run([oxy, "new", "live-web", "--webview"], cwd=temp, check=True, capture_output=True)
    from_copy(SIDE / "package.blood")

    def start():
        log = open(LOG, "w")
        return subprocess.Popen([oxy, "dev"], cwd=APP, stdout=log, stderr=log, start_new_session=True)

    def find(command, old=None):
        """The window of the app, and not the one of the app before it."""
        def window():
            if command.poll() is not None:
                raise Exception(f"oxy stopped with exit code {command.returncode}: {LOG.read_text()[-600:]}")
            found = subprocess.run(["xdotool", "search", "--onlyvisible", "--name", "^live-web$"], capture_output=True, text=True).stdout.split()
            return [pid for pid in (int(shell("xdotool", "getwindowpid", number)) for number in found) if not old or pid != old.pid]

        driver.app = Window(wait_for("the window", window, 90)[-1])
        return driver.app

    def live():
        command = start()
        try:
            old = find(command)
            wait_text("Count: 0"), click("Add"), wait_text("Count: 1")
            change(APP / "src-webview/index.html", "</main>", "<p>A new line</p></main>")
            wait_text("A new line"), wait_text("Count: 1")
            # A web tool deletes the page's folder before it makes it again.
            page = APP / "src-webview"
            page.rename(APP / "away"), time.sleep(1.5), (APP / "away").rename(page)
            change(page / "index.html", "A new line", "Another line")
            wait_text("Another line"), wait_text("Count: 1")
            # The app stays while the code has a mistake.
            change(STATE, "count: u64 = 0", "count: u64 = nothing")
            wait_for("oxy to say what happens", lambda: "from before this mistake" in LOG.read_text(), 60)
            wait_text("Count: 1")
            change(STATE, "count: u64 = nothing", "count: u64 = 7")
            find(command, old)
            old.wait()
            wait_text("Count: 7"), click("Add"), wait_text("Count: 8")
            close_app()
            if command.wait(20) != 0:
                raise Exception(f"exit code {command.returncode}")
        finally:
            if command.poll() is None:
                os.killpg(command.pid, signal.SIGKILL)

    def stop():
        command = start()
        app = find(command)
        command.kill()
        app.wait()

    test("oxy dev shows a new page in the open window, and new code in a new one", live)
    test("the app closes when oxy dev stops", stop)
