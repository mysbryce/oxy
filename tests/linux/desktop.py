"""File dialogs and notifications, in both front ends."""
import subprocess

from driver import ROOT, brightness, build, click, close_app, open_app, run as shell, temp, test, wait_for, wait_text, windows


def answer(*buttons, title=None):
    """Clicks these words in the dialog that the app opened. The last one closes it.

    No keys: GTK sends them to its search, its list of matching files or its box for a path, depending on the last dialog.
    """
    dialog = wait_for("the dialog", lambda: windows()[-1] if len(windows()) == 2 else None)
    name = shell("xdotool", "getwindowname", dialog).strip()
    if title and name != title:
        raise Exception(f"the title is '{name}'")
    for button in buttons:
        click(button)
    wait_for("the dialog to close", lambda: len(windows()) == 1)


def run():
    folder = temp / "some files"
    folder.mkdir()
    (folder / "letter.txt").write_text("text")

    desktop = temp / "portal"
    flags = shell("pkg-config", "--cflags", "--libs", "gio-2.0", check=True).split()
    shell("clang-19", ROOT / "tests/linux/portal.c", "-o", desktop, *flags, check=True)

    for kind in "native", "webview":
        program = build(f"desktop.{kind}.main")

        def dialogs():
            open_app(program, HOME=str(folder))
            wait_text("Nothing yet.")
            click("Open"), answer("Home", "letter.txt", "Open"), wait_text("some files/letter.txt")
            click("Open"), answer("Cancel"), wait_text("Open: cancelled")
            click("Folder"), answer("Home", "Select", title="Choose a folder"), wait_text("some files")
            click("Save"), answer("Home", "Save"), wait_text("some files/notes.txt")
            close_app()

        def notification():
            log = temp / f"{kind}.txt"
            watch = subprocess.Popen(["dbus-monitor", "interface='org.freedesktop.Notifications',member='Notify'"], stdout=open(log, "w"))
            try:
                open_app(program)
                click("Notify"), wait_text("Sent.")
                wait_for("the notification", lambda: all(part in log.read_text() for part in ('"Desktop"', '"Hello from Oxy"', '"Tom &amp; Ann &lt;3"', '"oxy-desktop-example"')))
                close_app()
            finally:
                watch.terminate()

        def colors():
            portal = subprocess.Popen([desktop, "2"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, bufsize=1)
            try:
                portal.stdout.readline()
                open_app(program), wait_text("Nothing yet.")
                wait_for("a light window", lambda: brightness() > 0.5, 5)
                print(1, file=portal.stdin)
                wait_for("a dark window", lambda: brightness() < 0.5, 5)
                print(0, file=portal.stdin)
                wait_for("a light window again", lambda: brightness() > 0.5, 5)
                close_app()
            finally:
                portal.kill()

        test(f"an app is light or dark, as the desktop says ({kind})", colors)
        test(f"file dialogs give the app a path ({kind})", dialogs)
        test(f"a notification arrives ({kind})", notification)
