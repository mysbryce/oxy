"""The native components."""
from driver import build, click, close_app, open_app, run as start, test, wait_text, write


def run():
    program = build("native.main")

    def components():
        open_app(program)
        wait_text("is empty")
        click("Type your name", below=38), write("Ann"), wait_text("Hello, Ann!")
        click("Add to list"), wait_text("Ann Ann")
        click("Clear"), wait_text("is empty")
        close_app()

    gallery = build("components.main")

    def keys():
        open_app(gallery)
        click("File"), wait_text("Delete")
        start("xdotool", "key", "Down", "Down", "Return"), wait_text("one was: Delete")
        click("File"), wait_text("Ctrl+N")
        start("xdotool", "key", "Escape", "Tab"), start("xdotool", "key", "shift+Tab", "Return"), wait_text("Ctrl+N")
        close_app()

    test("the native components work", components)
    test("the arrow keys move in a menu, Escape closes it, and its button has the keyboard again", keys)
