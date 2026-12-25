"""Files that somebody opens with an app or drops on its window, in both front ends."""
import os
import subprocess
from urllib.parse import quote

import driver
from driver import ROOT, build, close_app, open_app, run as shell, temp, test, wait_for, wait_text, windows


def run():
    folder = temp / "files"
    folder.mkdir()
    for name in "first note.txt", "second.txt", "100% third.txt":
        (folder / name).write_text("text")
    source = temp / "drag"
    flags = shell("pkg-config", "--cflags", "--libs", "gtk4", check=True).split()
    shell("clang-19", ROOT / "tests/linux/drag.c", "-o", source, *flags, check=True)

    # The app looks for its page in the current folder.
    page = temp / "attack/examples/desktop/webview/page"
    page.mkdir(parents=True)
    (page / "index.html").write_text("""<!doctype html><body style="font: 20px sans-serif; background: #000; color: #fff"><p id="a"></p><p id="b"></p>
<script>
  oxy.onState((state) => a.textContent = state.text);
  oxy.send({ Given: "/secret" }).then(() => "accepted", (error) => error.message).then((said) => setTimeout(() => b.textContent = `The page hears: ${said}`, 500));
</script>""")

    def named():
        open_app(build("desktop.webview.main"), temp / "attack")
        wait_text("Only the system sends this message"), wait_text("Nothing yet.")
        close_app()

    test("a page cannot name a file itself", named)

    for kind in "native", "webview":
        program = build(f"desktop.{kind}.main")

        def opened():
            open_app(program, arguments=["no such file.txt", folder / "first note.txt"])
            wait_text("Given: first note.txt")
            if kind == "webview":  # a native app on Linux opens a window for each start
                subprocess.run([program, "second.txt"], cwd=folder, check=True, timeout=15)
                wait_text("Given: second.txt")
            close_app()
            # The desktop gives an address instead of a path when the app has links too.
            open_app(program, arguments=[f"file://{quote(str(folder / '100% third.txt'))}"])
            wait_text("third.txt")
            close_app()

        def dropped():
            open_app(program), wait_text("Nothing yet.")
            shell("xdotool", "windowmove", windows()[-1], "300", "20")
            other = subprocess.Popen([source, folder / "first note.txt", folder / "second.txt"], env=os.environ)
            try:
                window = wait_for("the window with the files", lambda: shell("xdotool", "search", "--onlyvisible", "--name", "^oxy-drag$").split())[0]
                shell("xdotool", "windowmove", window, "0", "20", "sleep", "0.5")
                shell("xdotool", "mousemove", "--window", window, "60", "60", "sleep", "0.2", "mousedown", "1", "sleep", "0.3")
                for _ in range(20):
                    shell("xdotool", "mousemove_relative", "--", "25", "8", "sleep", "0.03")
                shell("xdotool", "sleep", "0.5", "mouseup", "1")
                wait_text("Given: second.txt")
            finally:
                other.kill(), other.wait()
            wait_for("the window", windows)  # xdotool finds nothing while another window goes
            close_app()

        test(f"a file opens with the app ({kind})", opened)
        if kind == "webview":
            test("a file dropped on the window comes to the app", dropped)
