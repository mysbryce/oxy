"""Builds, opens, reads and uses windows. It reads them from a picture: Blood's `ui` has no accessibility on Linux yet."""
import contextlib
import csv
import io
import os
import re
import shutil
import subprocess
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
temp = Path(tempfile.mkdtemp(prefix="oxy-tests-"))
own_env = dict(os.environ)  # `screen` moves the data folders, and Blood keeps its packages there
failed = 0
app = None


def test(name, body):
    global failed
    try:
        body()
        print(f"ok    {name}", flush=True)
    except Exception as error:
        failed += 1
        print(f"FAIL  {name}: {error}", flush=True)
    if app and app.poll() is None:
        app.kill()
        app.wait()


@contextlib.contextmanager
def screen():
    """A virtual screen with a window manager, so that nothing opens in front of the person who runs this."""
    number = next(n for n in range(90, 200) if not Path(f"/tmp/.X11-unix/X{n}").exists())
    os.environ |= {"DISPLAY": f":{number}", "XDG_DATA_HOME": str(temp / "data"), "XDG_CACHE_HOME": str(temp / "cache")}
    os.environ.pop("WAYLAND_DISPLAY", None)
    quiet = {"stdout": subprocess.DEVNULL, "stderr": subprocess.DEVNULL}
    server = subprocess.Popen(["Xvfb", os.environ["DISPLAY"], "-screen", "0", "1200x900x24"], **quiet)
    try:
        wait_for("the screen", lambda: Path(f"/tmp/.X11-unix/X{number}").exists())
        manager = subprocess.Popen(["openbox"], **quiet)
        bus = subprocess.Popen(["dbus-daemon", "--session", "--nofork", "--print-address"], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
        os.environ["DBUS_SESSION_BUS_ADDRESS"] = bus.stdout.readline().strip()
        yield
        manager.terminate(), bus.terminate()
    finally:
        server.terminate()
        shutil.rmtree(temp, ignore_errors=True)


def wait_for(what, check, seconds=20):
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        if found := check():
            return found
        time.sleep(0.1)
    raise Exception(f"waited {seconds} s for {what}")


def run(*command, **options):
    return subprocess.run(command, capture_output=True, text=True, **options).stdout


def build(entry):
    program = temp / entry
    if not program.exists():
        result = subprocess.run(["blood", "build", entry, "-o", program], cwd=ROOT, env=own_env, capture_output=True, text=True)
        if not program.exists():
            raise SystemExit(f"cannot build {entry}\n{result.stdout}{result.stderr}")
    return program


def windows():
    return run("xdotool", "search", "--onlyvisible", "--pid", str(app.pid)).split()


def open_app(program, folder=ROOT, **env):
    global app
    app = subprocess.Popen([program], cwd=folder, env=os.environ | env, stderr=open(temp / "stderr.txt", "w"))

    def ready():
        if app.poll() is not None:
            raise Exception(f"the app stopped with exit code {app.returncode}: {(temp / 'stderr.txt').read_text()[-400:]}")
        return windows()

    wait_for("the window", ready)


def close_app():
    run("wmctrl", "-i", "-c", windows()[-1])
    if app.wait(10) != 0:
        raise Exception(f"the app ended with exit code {app.returncode}")


def words():
    """Every word in the window, with the middle of its place."""
    found = []
    # The first picture has everything. The second has only the light text, for words on a button.
    for contrast in ["-auto-level"], ["-level", "25%,60%"]:
        picture = temp / "window.png"
        run("import", "-window", windows()[-1], picture, check=True)
        run("mogrify", "-colorspace", "gray", *contrast, "-negate", "-resize", "300%", picture, check=True)
        rows = csv.DictReader(io.StringIO(run("tesseract", picture, "-", "--psm", "11", "tsv", check=True)), delimiter="\t", quoting=csv.QUOTE_NONE)
        found += [
            (row["text"], (int(row["left"]) + int(row["width"]) // 2) // 3, (int(row["top"]) + int(row["height"]) // 2) // 3)
            for row in rows
            if (row["text"] or "").strip()
        ]
    return found


def plain(text):
    """Pictures of `0` and `O`, or `1`, `l` and `I`, look the same, and small marks get lost."""
    return re.sub("[^a-z0-9]", "", text.lower()).replace("o", "0").replace("l", "1").replace("i", "1")


def wait_seen(what, find):
    """Waits until `find` returns something for the words in the window. The error says what they were."""
    seen = []

    def check():
        seen[:] = words()
        return find(seen)

    try:
        return wait_for(f"'{what}'", check)
    except Exception as error:
        raise Exception(f"{error}, but the window shows '{' '.join(word for word, _, _ in seen)}'") from None


def wait_text(text):
    wait_seen(text, lambda seen: plain(text) in plain("".join(word for word, _, _ in seen)))


def click(text, below=0):
    """Clicks the first word of `text`, or that many pixels below it. A word with a colon after it is not a button."""
    first = plain(text.split()[0])
    _, x, y = wait_seen(text, lambda seen: next((w for w in seen if plain(w[0]) == first and not w[0].endswith(":")), None))
    run("xdotool", "mousemove", "--window", windows()[-1], str(x), str(y + below), "click", "1")


def write(text):
    run("xdotool", "type", "--delay", "30", text)


def press(key):
    run("xdotool", "key", key)
