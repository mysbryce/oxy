"""File dialogs and notifications, in both front ends."""
import subprocess

from driver import build, click, close_app, open_app, run as shell, temp, test, wait_for, wait_text, windows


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

        test(f"file dialogs give the app a path ({kind})", dialogs)
        test(f"a notification arrives ({kind})", notification)
