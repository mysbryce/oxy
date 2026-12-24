"""The `oxy` command: a new webview app runs with `oxy dev`, tests itself with `oxy test`, builds with `oxy build`, and can use a web tool.

shortcut: no native app, because Blood 0.0.22 cannot build a downloaded `ui` on Linux (blood#229), add it when Blood can
"""
import os
import re
import signal
import socket
import subprocess
from pathlib import Path

import driver
import react
import updates
from driver import ROOT, build, click, close_app, run as shell, temp, test, wait_for, wait_text

GITHUB = "https://github.com/mysbryce/oxy"
APP = temp / "new-web"
SIDE = APP / "src-oxy"


def version():
    return re.search(r'version: "(.+?)"', (ROOT / "pkg/oxy/package.blood").read_text())[1]


def copy_repository():
    """New apps get Oxy from GitHub. This one gets this working copy instead, from a Git repository made of its files."""
    copy = temp / "oxy-copy"
    files = shell("git", "ls-files", "-z", "--cached", "--others", "--exclude-standard", cwd=ROOT).split("\0")
    copy.mkdir()
    subprocess.run(["tar", "cf", temp / "copy.tar", *(f for f in files if f and (ROOT / f).is_file())], cwd=ROOT, check=True)
    subprocess.run(["tar", "xf", temp / "copy.tar"], cwd=copy, check=True)
    for command in ["init -q -b main", "add -A", "-c user.name=test -c user.email=test@localhost commit -q -m copy", f"tag v{version()}"]:
        subprocess.run(["git", *command.split()], cwd=copy, check=True)
    return copy


def run():
    oxy = build("oxy.cli.main")
    copy = copy_repository()
    os.environ["BLOOD_PKG_ALLOW_LOCAL"] = "1"

    def new():
        subprocess.run([oxy, "new", "new-web", "--webview"], cwd=temp, check=True, capture_output=True)
        manifest = SIDE / "package.blood"
        text = manifest.read_text()
        if GITHUB not in text:
            raise Exception("the app does not get Oxy from GitHub")
        manifest.write_text(text.replace(GITHUB, f"file://{copy}"))

    def vite():
        subprocess.run([oxy, "create", "new-vite", "--vite", "svelte-ts"], cwd=temp, check=True, capture_output=True, timeout=120)
        app = temp / "new-vite"
        manifest, types = app / "src-oxy/package.blood", app / "src-webview/src/oxy.d.ts"
        manifest.write_text(manifest.read_text().replace(GITHUB, f"file://{copy}"))
        before = types.read_text()
        subprocess.run([oxy, "test"], cwd=app, check=True, capture_output=True, timeout=120)
        if types.read_text() != before:
            raise Exception("the types of the starter are not the ones that oxy writes")

    def dev(text="Count: "):
        log = open(temp / "oxy.txt", "w")
        command = subprocess.Popen([oxy, "dev"], cwd=APP, stdout=log, stderr=log, start_new_session=True)

        def window():
            if command.poll() is not None:
                raise Exception(f"oxy stopped with exit code {command.returncode}: {(temp / 'oxy.txt').read_text()[-600:]}")
            return shell("xdotool", "search", "--onlyvisible", "--name", "^new-web$").split()

        try:
            number = wait_for("the window", window, 90)[-1]
            driver.app = Window(int(shell("xdotool", "getwindowpid", number)), command)
            wait_text(f"{text}0"), click("Add"), wait_text(f"{text}1")
            close_app()
        finally:
            if command.poll() is None:
                os.killpg(command.pid, signal.SIGKILL)

    def tests():
        subprocess.run([oxy, "test"], cwd=APP, check=True, capture_output=True, timeout=90)
        code = SIDE / "main.blood"
        good = code.read_text()
        code.write_text(good.replace("s.count + 1", "s.count + 2"))
        wrong = subprocess.run([oxy, "test"], cwd=APP, capture_output=True, text=True, timeout=90)
        code.write_text(good)
        said = wrong.stdout + wrong.stderr
        if wrong.returncode != 1 or 'step 3: the window shows "new-web Count: 2' not in said:
            raise Exception(f"exit code {wrong.returncode}: {said[-600:]}")

    def apart():
        saved = Path(os.environ["XDG_DATA_HOME"]) / "new-web/settings.json"
        saved.parent.mkdir(parents=True, exist_ok=True)
        saved.write_text("mine")
        page, extra = APP / "src-webview/index.html", SIDE / "apart_tests.blood"
        good = page.read_text()
        page.write_text(good.replace("</html>", SELECT + "</html>"))
        extra.write_text(APART)
        done = subprocess.run([oxy, "test"], cwd=APP, capture_output=True, text=True, timeout=90)
        page.write_text(good), extra.unlink()
        if done.returncode or saved.read_text() != "mine" or (SIDE / ".blood/oxy-test").exists():
            raise Exception(f"exit code {done.returncode}, and the app has {saved.read_text()}: {(done.stdout + done.stderr)[-600:]}")
        saved.unlink()

    def use(program):
        driver.open_app(program, Path("/"))
        wait_text("Count: 0"), click("Add"), wait_text("Count: 1")
        close_app()

    def release():
        subprocess.run([oxy, "build"], cwd=APP, check=True, capture_output=True, timeout=90)
        archive = next((SIDE / "release").glob("new-web-0.1.0-*.tar.gz"))
        portable = temp / "portable"
        portable.mkdir()
        subprocess.run(["tar", "xzf", archive], cwd=portable, check=True)
        use(portable / "new-web/new-web")

    def installer():
        (SIDE / "oxy.json").write_text('{ "title": "My new app", "publisher": "Me", "page": "../src-webview" }')
        manifest, entry = SIDE / "package.blood", Path("/usr/share/applications/new-web.desktop")
        for version in ["0.1.0", "0.2.0"]:
            manifest.write_text(manifest.read_text().replace('version: "0.1.0"', f'version: "{version}"'))
            subprocess.run([oxy, "build", "deb"], cwd=APP, check=True, capture_output=True, timeout=90)
            shell("sudo", "dpkg", "-i", next((SIDE / "release").glob(f"new-web_{version}_*.deb")))
            if shell("dpkg-query", "-W", "-f", "${Version} ${Maintainer}", "new-web") != f"{version} Me" or "Name=My new app" not in entry.read_text():
                raise Exception(f"the system does not know version {version}")
            use("/usr/bin/new-web")
        shell("sudo", "dpkg", "-r", "new-web")
        left = [path for path in [entry, Path("/usr/bin/new-web"), Path("/usr/lib/new-web")] if path.exists()]
        if left:
            raise Exception(f"still there: {left}")

    def web_tool():
        (SIDE / "oxy.json").write_text('{ "page": "../src-webview", "dev": "python3 serve.py", "devUrl": "http://localhost:5179" }')
        (APP / "src-webview/serve.py").write_text(SERVE)
        dev("Served: ")
        with socket.socket() as probe:
            if probe.connect_ex(("127.0.0.1", 5179)) == 0:
                raise Exception("the web tool still runs")

    test("oxy new makes a webview app", new)
    test("oxy create makes an app with Vite, and its tests pass", vite)
    test("oxy dev runs it", dev)
    test("oxy test runs its tests, and says which step failed", tests)
    test("a test cannot change what the app has saved, or wait for a dialog, and it can use a select", apart)
    test("oxy build makes it, and it runs from any folder", release)
    if os.environ.get("CI"):
        test("the Debian package installs, updates and leaves again", installer)
        updates.run(oxy, GITHUB, copy)
    else:
        print("skip  the Debian package: it needs a computer that nobody uses")
    test("oxy dev starts the web tool, shows its page, and stops it", web_tool)
    react.run(oxy, GITHUB, copy)


SELECT = """<label>Size <select onchange="document.title = this.value; chosen.textContent = 'It is ' + this.value"><option value="s">Small</option><option value="l">Large</option></select></label><p id="chosen"></p>"""
APART = """namespace new_web

test "settings and dialogs" {
    provide { oxy.desktop.DesktopSys } {
        assert oxy.desktop.load_settings(WINDOW, State {}).count == 0
        oxy.desktop.save_settings(WINDOW, State { count: 5 })?
        assert oxy.desktop.load_settings(WINDOW, State {}).count == 5
        assert oxy.desktop.save_file(.{})? is .None
    }
}

test "a select" {
    provide { oxy.webview.Host, oxy.desktop.DesktopSys } {
        oxy.webview.check(WINDOW, State {}, update, PAGE, [.Type("Size", "Large"), .See("It is l")])?
    }
}
"""

SERVE = """
import time
from http.server import BaseHTTPRequestHandler, HTTPServer
class Page(BaseHTTPRequestHandler):
    def do_GET(self):
        self.send_response(200), self.send_header("Content-Type", "text/html; charset=utf-8"), self.end_headers()
        self.wfile.write(open("index.html").read().replace("Count:", "Served:").encode())
time.sleep(1)
HTTPServer(("127.0.0.1", 5179), Page).serve_forever()
"""


class Window:
    """The app that `oxy dev` started. It has ended when `oxy` has."""

    def __init__(self, pid, command):
        self.pid, self.poll, self.wait, self.kill = pid, command.poll, command.wait, command.kill

    returncode = property(lambda self: self.poll())
