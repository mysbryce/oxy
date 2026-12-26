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
    os.environ |= {"DISPLAY": f":{number}", "XDG_DATA_HOME": str(temp / "data"), "XDG_CACHE_HOME": str(temp / "cache"), "XDG_CONFIG_HOME": str(temp / "settings")}
    (temp / "settings/gtk-4.0").mkdir(parents=True)  # a page is dark like a native window, because tesseract reads that better
    (temp / "settings/gtk-4.0/settings.ini").write_text("[Settings]\ngtk-application-prefer-dark-theme=1\n")
    os.environ.pop("WAYLAND_DISPLAY", None)
    quiet = {"stdout": subprocess.DEVNULL, "stderr": subprocess.DEVNULL}
    server = subprocess.Popen(["Xvfb", os.environ["DISPLAY"], "-screen", "0", "1200x900x24"], **quiet)
    try:
        wait_for("the screen", lambda: Path(f"/tmp/.X11-unix/X{number}").exists())
        manager = subprocess.Popen(["openbox"], **quiet)
        compositor = subprocess.Popen(["xcompmgr"], **quiet)  # without one, no window can be transparent
        bus = subprocess.Popen(["dbus-daemon", "--session", "--nofork", "--print-address"], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
        os.environ["DBUS_SESSION_BUS_ADDRESS"] = bus.stdout.readline().strip()
        yield
        manager.terminate(), compositor.terminate(), bus.terminate()
    finally:
        server.terminate()
        shutil.rmtree(temp, ignore_errors=True)


def wait_for(what, check, seconds=20):
    end = time.monotonic() + seconds
    late = False
    while not late:
        # The last look starts when the time is over: on a busy computer, reading one picture can take all of it.
        late = time.monotonic() > end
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


def open_app(program, folder=ROOT, arguments=(), **env):
    global app
    app = subprocess.Popen([program, *arguments], cwd=folder, env=os.environ | env, stderr=open(temp / "stderr.txt", "w"))

    def ready():
        if app.poll() is not None:
            raise Exception(f"the app stopped with exit code {app.returncode}: {(temp / 'stderr.txt').read_text()[-400:]}")
        return windows()

    wait_for("the window", ready)
    return app


def app_window():
    return windows()[-1]


def close_app():
    run("wmctrl", "-i", "-c", windows()[-1])
    if app.wait(10) != 0:
        raise Exception(f"the app ended with exit code {app.returncode}")


def brightness(window=None):
    """How bright the window is on average, from 0 to 1."""
    picture = temp / "brightness.png"
    run("import", "-window", window or app_window(), picture, check=True)
    return float(run("convert", picture, "-colorspace", "gray", "-format", "%[fx:mean]", "info:", check=True))


def words(window=None, light_text=None):
    """Every word in the window, with the middle of its place."""
    found = []
    target = window or next(reversed(windows()), None)
    # The first picture has everything. The second has only the light text, for words on a button.
    for contrast in ["-auto-level"], ["-level", "25%,60%"]:
        picture = temp / "window.png"
        # A window that comes and goes has no picture for a moment.
        try:
            if not target or subprocess.run(["import", "-window", target, picture], capture_output=True, timeout=10).returncode != 0:
                return []
        except subprocess.TimeoutExpired:  # it waits for ever when the window closes at the wrong moment
            return []
        light_words = light_text
        if light_text is None:
            is_light = float(run("convert", picture, "-colorspace", "gray", "-format", "%[fx:mean]", "info:")) > 0.5
            light_words = not is_light or contrast[0] == "-level"
            if is_light and light_words:  # a light window becomes as dark as its buttons
                contrast = ["-fuzz", "8%", "-fill", "black", "-draw", "color 3,3 floodfill", *contrast]
        run("mogrify", "-colorspace", "gray", *contrast, *(["-negate"] if light_words else []), "-resize", "300%", picture, check=True)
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


def click_at(x, y):
    """Clicks a place in the window. Without a title bar from the system, the picture reader finds no buttons there."""
    run("xdotool", "mousemove", "--window", app_window(), str(x), str(y), "click", "1")


def drag(x, y, right, down):
    """Presses the mouse at a place in the window, moves it in steps as a hand does, and lets go."""
    run("xdotool", "mousemove", "--window", app_window(), str(x), str(y), "sleep", "0.2", "mousedown", "1", "sleep", "0.3")
    for _ in range(10):
        run("xdotool", "mousemove_relative", "--", str(right // 10), str(down // 10), "sleep", "0.03")
    run("xdotool", "sleep", "0.2", "mouseup", "1", "sleep", "0.3")


def screen_color(x, y):
    """Red, green and blue of one point on the screen, from 0 to 255."""
    text = run("import", "-window", "root", "-crop", f"1x1+{x}+{y}", "-depth", "8", "txt:-", check=True)
    return tuple(int(n) for n in re.search(r"\((\d+),(\d+),(\d+)", text).groups())
