"""An installed app opens its links, and replaces itself with a newer version from a server on this computer."""
import functools
import http.server
import os
import re
import shutil
import subprocess
import threading
from pathlib import Path

import driver
from command import from_copy, prepare
from driver import ROOT, click, close_app, run as shell, temp, test, wait_for, wait_text

APP = temp / "new-updates/src-oxy"
PROGRAM = "/usr/lib/new-updates/new-updates"


class Quiet(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *_):
        pass


class Installed:
    """An app that this script did not start."""

    def __init__(self, pid):
        self.pid, self.returncode = pid, 0

    def poll(self):
        return None if Path(f"/proc/{self.pid}/exe").exists() else 0

    def wait(self, timeout=20):
        wait_for("the end of the app", lambda: self.poll() is not None, timeout)
        return 0

    def kill(self):
        subprocess.run(["kill", "-9", str(self.pid)], check=False)


def newest():
    return next(APP.glob("release/new-updates_0.2.0_*.deb"))


def run():
    if not os.environ.get("CI"):
        print("skip  updates: they need a computer that nobody uses")
        return
    oxy, _ = prepare()

    def two_versions():
        subprocess.run([oxy, "new", "new-updates", "--webview"], cwd=temp, check=True, capture_output=True)
        said = [subprocess.run([oxy, "key"], cwd=APP, check=True, capture_output=True, text=True).stderr for _ in range(2)]
        key = [re.search(r'"key": "([^"]+)"', text)[1] for text in said]
        if key[0] != key[1]:
            raise Exception("the second key is another one")
        shutil.copy(ROOT / "tests/updates/app.txt", APP / "main.blood")
        shutil.copy(ROOT / "tests/updates/page.html", APP.parent / "src-webview/index.html")
        for folder in ["state", "tests"]:
            shutil.rmtree(APP / folder)
        (APP / "oxy.json").write_text(f'{{ "page": "../src-webview", "links": "new-updates", "files": ["newnote"], "updates": "http://localhost:5181", "key": "{key[0]}" }}')
        manifest = APP / "package.blood"
        from_copy(manifest)
        text = manifest.read_text().replace('"oxy.desktop"', '"oxy.update"').replace("pkg/oxy/desktop", "pkg/oxy/update")
        for version in ["0.1.0", "0.2.0"]:
            manifest.write_text(text.replace('version: "0.1.0"', f'version: "{version}"'))
            made = subprocess.run([oxy, "build", "deb"], cwd=APP, capture_output=True, text=True, timeout=120)
            if made.returncode or not list(APP.glob("release/update-linux-*.json")):
                raise Exception(made.stderr[-600:])
        # Nobody is here to type a password.
        fake = temp / "bin/pkexec"
        fake.parent.mkdir()
        fake.write_text('#!/bin/sh\nexec sudo -n "$@"\n')
        fake.chmod(0o755)

    def start(*link):
        driver.open_app("/usr/bin/new-updates", Path("/"), link, PATH=f"{temp}/bin:{os.environ['PATH']}")

    def links():
        shell("sudo", "dpkg", "-i", next(APP.glob("release/new-updates_0.1.0_*.deb")))
        entry = Path("/usr/share/applications/new-updates.desktop").read_text()
        if "MimeType=x-scheme-handler/new-updates;application/x-new-updates-newnote;" not in entry or "Exec=/usr/bin/new-updates %U" not in entry:
            raise Exception(entry)
        start("new-updates://open?id=5")
        wait_text("open?id=5")
        subprocess.run(["/usr/bin/new-updates", "new-updates://second"], check=True, timeout=20)
        wait_text("second")

    def files():
        note = temp / "my list.newnote"
        note.write_text("text")
        kind = shell("gio", "info", "-a", "standard::content-type", note)
        if "application/x-new-updates-newnote" not in kind:
            raise Exception(kind)
        start()
        subprocess.run(["gio", "launch", "/usr/share/applications/new-updates.desktop", note], check=True, timeout=20)
        wait_text("my list.newnote")

    def changed():
        start()
        good = newest().read_bytes()
        newest().write_bytes(good + b"\n")
        try:
            click("Check"), wait_text("Ready 0.2.0")
            click("Update"), wait_text("developer signed")
        finally:
            newest().write_bytes(good)

    def replace():
        start()
        old = driver.app
        click("Check"), wait_text("Ready 0.2.0")
        click("Update")
        old.wait(timeout=60)
        pid = wait_for("the new version", lambda: subprocess.run(["pgrep", "-fx", PROGRAM], capture_output=True, text=True).stdout.split(), 30)[0]
        driver.app = Installed(int(pid))
        wait_for("its window", lambda: shell("xdotool", "search", "--onlyvisible", "--name", "^new-updates$"), 30)
        wait_text("This is 0.2.0")
        click("Check"), wait_text("Newest")
        close_app()
        shell("sudo", "dpkg", "-r", "new-updates")

    test("oxy key makes a key once, and oxy build signs with it", two_versions)
    server = http.server.ThreadingHTTPServer(("127.0.0.1", 5181), functools.partial(Quiet, directory=APP / "release"))
    threading.Thread(target=server.serve_forever, daemon=True).start()
    test("a link starts the installed app, and an open one gets the next link", links)
    test("a file of the app opens with it", files)
    test("a new version that somebody has changed is refused", changed)
    test("the app replaces itself with the new version, and opens again", replace)
    server.shutdown()
