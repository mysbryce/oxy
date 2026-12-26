"""The native components."""
import time

from driver import app_window, build, click, click_at, close_app, drag, open_app, plain, run as start, test, wait_for, wait_seen, wait_text, words, write


def wait_gone(text):
    wait_for(f"the window without '{text}'", lambda: plain(text) not in plain("".join(word for word, _, _ in words())))


def run_mouse(x, y, button):
    start("xdotool", "mousemove", "--window", app_window(), str(x), str(y), "click", button)


def run():
    program = build("native.main")

    def components():
        open_app(program)
        wait_text("is empty")
        click("Type your name", below=38), write("Ann"), wait_text("Hello, Ann!")
        click("Add to list"), wait_text("Ann Ann")
        click("Clear"), wait_text("is empty")
        close_app()

    threads = build("threads.main")

    def idle():
        open_app(threads)
        time.sleep(6)  # taking a picture of the window would wake it too
        wait_text("All in time")
        close_app()

    rows = build("rows.main")

    def long_list():
        open_app(rows)
        wait_text("Opened: 0"), wait_text("Row 3")
        start("xdotool", "mousemove", "--window", app_window(), "300", "250", "click", "--repeat", "60", "--delay", "30", "5")
        number, x, y = wait_seen("a row further down", lambda seen: next((w for w in seen if w[0].isdigit() and int(w[0]) > 40), None))
        click_at(x, y), wait_text(f"Opened: {number}")
        run_mouse(90, 45, "3"), wait_text("Close the row")  # the window has a zoom, so the place of the mouse is another one in the app
        click("Close"), wait_text("Opened: 0")
        close_app()

    gallery = build("components.main")

    def keys():
        open_app(gallery)
        click("File"), wait_text("Delete")
        start("xdotool", "key", "--delay", "200", "Down", "Down", "Return"), wait_text("one was: Delete")
        click("File"), wait_text("Ctrl+N")
        start("xdotool", "key", "--delay", "200", "Escape", "Tab"), start("xdotool", "key", "--delay", "200", "shift+Tab", "Return"), wait_text("Ctrl+N")
        close_app()

    def panels():
        open_app(gallery)
        click("Panels"), wait_text("200 wide")
        run_mouse(560, 165, "3"), wait_text("Select all")
        click("Select all"), wait_text("one was: Select all")
        run_mouse(560, 165, "3"), wait_text("Copy"), start("xdotool", "key", "Escape"), wait_gone("Copy")
        drag(425, 200, 100, 0), wait_text("300 wide")
        start("xdotool", "key", "Left"), wait_text("284 wide"), start("xdotool", "key", "Left"), wait_text("268 wide")
        drag(493, 200, -260, 0), wait_text("120 wide")  # no smaller than its minWidth
        start("xdotool", "key", "Left"), wait_text("120 wide")
        close_app()

    def right_to_left():
        open_app(gallery)
        wait_text("Right to left"), click_at(245, 261), time.sleep(0.5)  # another button says "Right" too
        click("Outline"), wait_text("one was: Outline")
        for keys, name in (("Tab",), "Ghost"), (("shift+Tab",), "Outline"), (("shift+Tab",), "Secondary"):
            start("xdotool", "key", *keys), time.sleep(0.3), start("xdotool", "key", "Return"), wait_text(f"one was: {name}")
        click("Panels"), click("File"), wait_text("Close")
        start("xdotool", "key", "Left"), wait_text("Clipboard")
        start("xdotool", "key", "Escape"), wait_gone("Clipboard")
        drag(435, 200, -100, 0), wait_text("300 wide")
        start("xdotool", "key", "Right"), wait_text("284 wide")
        # The safe button of a question comes first, also when the other one is drawn before it.
        click("In front"), click("Question"), wait_text("Nobody can bring"), time.sleep(0.5)
        start("xdotool", "key", "Return"), wait_gone("Nobody can bring")
        click("Question"), wait_text("Nobody can bring"), time.sleep(0.5)
        start("xdotool", "key", "Tab"), time.sleep(0.3), start("xdotool", "key", "Return"), wait_text("Message 1")
        close_app()

    def dialogs():
        open_app(gallery)
        click("In front"), click("Question"), wait_text("Nobody can bring")
        click_at(840, 600), time.sleep(0.5), wait_text("Nobody can bring")
        start("xdotool", "key", "Escape"), wait_gone("Nobody can bring")
        for close in (lambda: click_at(300, 600), lambda: start("xdotool", "key", "Escape"), lambda: start("xdotool", "key", "--delay", "200", "Tab", "Return")):
            click("Drawer"), wait_text("It comes from"), time.sleep(1)  # then its first control has the keyboard, and Tab goes to "Done"
            close(), wait_gone("It comes from")
        close_app()

    def number():
        open_app(gallery)
        click("Groups"), wait_text("From 1 to 9")
        wait_gone("5"), wait_gone("4")  # the number is the only one on the page
        # Tab leaves the field, because the picture reader cannot read a digit beside the caret.
        click_at(760, 295), start("xdotool", "key", "--delay", "200", "Up", "Up", "Up", "Tab"), wait_text("5")
        click_at(760, 295), start("xdotool", "key", "--delay", "200", "Down", "Tab"), wait_text("4")
        close_app()

    def menubar():
        open_app(gallery)
        click("Panels"), click("File"), wait_text("Ctrl+N")
        start("xdotool", "key", "Right"), wait_text("Clipboard")
        start("xdotool", "key", "--delay", "200", "Left", "Left"), wait_text("Zoom in")
        start("xdotool", "mousemove", "--window", app_window(), "290", "38"), wait_text("Clipboard")
        start("xdotool", "key", "Return"), wait_text("one was: Cut")
        close_app()

    test("the native components work", components)
    test("messages from a thread wake a window that nobody touches", idle)
    test("a long list shows its rows while the wheel turns, and they work", long_list)
    test("the arrow keys move in a menu, Escape closes it, and its button has the keyboard again", keys)
    test("the line between two parts moves with the mouse and the arrow keys", panels)
    test("the keys and the mouse work from right to left", right_to_left)
    test("a click beside a question does not close it, and one beside a drawer does", dialogs)
    test("the up and down keys count in a number field", number)
    test("the mouse and the arrow keys go from one menu of a menu bar to the next", menubar)
