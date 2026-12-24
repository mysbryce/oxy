"""The native components."""
from driver import build, click, close_app, open_app, test, wait_text, write


def run():
    program = build("native.main")

    def components():
        open_app(program)
        wait_text("is empty")
        click("Type your name", below=38), write("Ann"), wait_text("Hello, Ann!")
        click("Add to list"), wait_text("Ann Ann")
        click("Clear"), wait_text("is empty")
        close_app()

    test("the native components work", components)
