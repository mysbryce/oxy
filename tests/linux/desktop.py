"""File dialogs and notifications, in both front ends."""
import subprocess

from driver import build, click, close_app, open_app, press, run as shell, temp, test, wait_for, wait_text, windows, words, write


def answer(path, title=None):
    """Types `path` in the dialog that the app opened, or cancels it. GTK shows a box for the path after the first `/`."""
    dialog = wait_for("the dialog", lambda: windows()[-1] if len(windows()) == 2 else None)
    name = shell("xdotool", "getwindowname", dialog).strip()
    if title and name != title:
        raise Exception(f"the title is '{name}'")
    wait_for("the dialog to take the keyboard", lambda: shell("xdotool", "getactivewindow").strip() == dialog)
    wait_text("Cancel")  # keys that arrive before the dialog is drawn get lost
    if path:
        write(str(path)), wait_text(path.name)
    for _ in range(4):  # the first Enter can go to GTK's list of matching files
        press("Return" if path else "Escape")
        try:
            return wait_for("the dialog to close", lambda: len(windows()) == 1, 3)
        except Exception as error:
            problem = error
    raise Exception(f"{problem} after '{path or 'Escape'}', and it shows '{' '.join(word for word, _, _ in words())}'")


def run():
    folder = temp / "some files"
    folder.mkdir()
    (folder / "letter.txt").write_text("text")

    for kind in "native", "webview":
        program = build(f"desktop.{kind}.main")

        def dialogs():
            open_app(program)
            wait_text("Nothing yet.")
            click("Open"), answer(folder / "letter.txt"), wait_text("some files/letter.txt")
            click("Open"), answer(None), wait_text("Open: cancelled")
            click("Folder"), answer(folder, "Choose a folder"), wait_text("some files")
            click("Save"), answer(folder / "new"), wait_text("some files/new.txt")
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
