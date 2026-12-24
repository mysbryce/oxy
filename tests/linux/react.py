"""`cli.py` runs this. The React example tests itself through its dev server, gets its types from Blood, and builds."""
import shutil
import subprocess
from pathlib import Path

import driver
from driver import ROOT, close_app, temp, test, wait_text

APP = temp / "react"


def run(oxy, github, copy):
    types = APP / "src-webview/src/oxy.d.ts"

    def call(command, code=0, folder=APP):
        done = subprocess.run(command, cwd=folder, capture_output=True, text=True, timeout=120)
        if (done.returncode == 0) != (code == 0):
            raise Exception(f"exit code {done.returncode}: {(done.stdout + done.stderr)[-900:]}")
        return done.stdout + done.stderr

    def tests():
        shutil.copytree(copy / "examples/react", APP)
        manifest = APP / "src-oxy/package.blood"
        manifest.write_text(manifest.read_text().replace(github, f"file://{copy}"))
        types.unlink()
        call(["npm", "ci", "--no-audit", "--no-fund"], folder=APP / "src-webview")
        call([oxy, "test"])
        if types.read_text() != (ROOT / "examples/react/src-webview/src/oxy.d.ts").read_text():
            raise Exception("examples/react/src-webview/src/oxy.d.ts is old: run `oxy test` there")

    def release():
        call([oxy, "build", "folder"])
        driver.open_app(APP / "src-oxy/release/react/react", Path("/"))
        wait_text("0 tasks left")
        close_app()

    def mistake():
        page = APP / "src-webview/src/App.tsx"
        page.write_text(page.read_text().replace('"RemoveDone"', '"RemoveAll"'))
        said = call([oxy, "build", "folder"], 1)
        if "not assignable to parameter of type 'Msg'" not in said:
            raise Exception(said[-900:])

    test("the React example passes its tests, and gets its types", tests)
    test("oxy build makes the React example, and it runs from any folder", release)
    test("a message that the app does not have stops oxy build", mistake)
