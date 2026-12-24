"""Webview windows: allowed calls, a missing page, a system without the sandbox, and closing early."""
import os
import subprocess

from driver import build, click, close_app, open_app, run as shell, temp, test, wait_text


def run():
    program = build("webview.main")

    def calls():
        open_app(program)
        click("Greet"), wait_text("Hello, Ann! This is Blood.")
        click("Not allowed"), wait_text('The app does not allow "delete_everything".')
        close_app()

    def missing_page():
        code = subprocess.run([program], cwd=temp, capture_output=True, timeout=10).returncode
        if code != 1:
            raise Exception(f"exit code {code}")

    def early():
        for _ in range(3):
            open_app(program)
            close_app()

    def no_sandbox():
        # A `bwrap` that fails, as it does where the system does not allow it.
        shell("sudo", "-n", "sh", "-c", "mv /usr/bin/bwrap /usr/bin/bwrap.real && cp /bin/false /usr/bin/bwrap", check=True)
        try:
            calls()
            if "without it" not in (temp / "stderr.txt").read_text():
                raise Exception("the app did not say that it has no sandbox")
        finally:
            shell("sudo", "-n", "mv", "/usr/bin/bwrap.real", "/usr/bin/bwrap", check=True)

    test("a page calls an allowed function, and no other", calls)
    test("a missing page is an error", missing_page)
    test("closing before the page loads is not an error", early)
    if os.environ.get("CI"):  # it changes a program of the system for a moment
        test("a page works on a system that does not allow the sandbox", no_sandbox)
