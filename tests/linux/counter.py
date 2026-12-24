"""The same app in both front ends. It must behave the same in both."""
from driver import build, click, close_app, open_app, test, wait_text


def run():
    for entry in "counter.native.main", "counter.webview.main":
        program = build(entry)

        def counts():
            open_app(program)
            wait_text("Count: 0")
            click("Add"), wait_text("Count: 1")
            click("Add"), wait_text("Count: 2")
            click("Reset"), wait_text("Count: 0")
            close_app()

        test(f"{entry} counts", counts)
