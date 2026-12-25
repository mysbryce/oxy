"""`oxy create`: it asks its questions in a terminal, gets a page from Vite, and says what went wrong."""
import fcntl
import os
import pty
import select
import shutil
import struct
import subprocess
import termios
import time

from command import from_copy, prepare, version
from driver import temp, test, wait_for


def run():
    oxy, _ = prepare()

    def vite():
        subprocess.run([oxy, "create", "new-vite", "--vite", "svelte-ts"], cwd=temp, check=True, capture_output=True, timeout=120)
        app = temp / "new-vite"
        types = app / "src-webview/src/oxy.d.ts"
        from_copy(app / "src-oxy/package.blood")
        before = types.read_text()
        subprocess.run([oxy, "test"], cwd=app, check=True, capture_output=True, timeout=120)
        if types.read_text() != before:
            raise Exception("the types of the starter are not the ones that oxy writes")
        subprocess.run([oxy, "build", "portable"], cwd=app, check=True, capture_output=True, timeout=120)
        if not list((app / "src-oxy/release/new-vite").rglob("index.html")):
            raise Exception("oxy build did not put the page of Vite next to the program")

    def existing():
        """The page of the app above, as a web project that nobody made with Oxy."""
        project = temp / "web"
        shutil.copytree(temp / "new-vite/src-webview", project, symlinks=True)
        before = sorted(project.iterdir())
        said = subprocess.run([oxy, "init", "my-web"], cwd=project, check=True, capture_output=True, text=True, timeout=20).stderr
        if "the Vite project" not in said or sorted(project.iterdir()) != sorted([*before, project / "src-oxy"]):
            raise Exception(f"oxy init left {sorted(project.iterdir())}, and said {said}")
        from_copy(project / "src-oxy/package.blood")
        subprocess.run([oxy, "test"], cwd=project, check=True, capture_output=True, timeout=120)
        subprocess.run([oxy, "build", "portable"], cwd=project, check=True, capture_output=True, timeout=120)
        if not list((project / "src-oxy/release/my-web").rglob("index.html")):
            raise Exception("oxy build did not put the page next to the program")

    def refused():
        (temp / "full").mkdir()
        (temp / "full/file").touch()
        nothing = {**os.environ, "PATH": "/nowhere"}
        for words, code, why, env in [
            (["--version"], 0, f"oxy {version()}", None), (["create"], 2, "needs a terminal", None), (["new", "asked"], 2, "needs a terminal", None),
            (["create", "asked", "--vue"], 2, "oxy create", None), (["create", "asked", "--vite"], 2, "oxy create", None), (["create", "--native"], 2, "oxy create", None),
            (["create", "asked", "--vite", "angular"], 1, "no template `angular`", None), (["create", "asked", "--vite", "vue"], 1, "needs Node.js", nothing),
            (["init"], 1, "no package.json here", None), (["init", "--vue"], 2, "oxy init", None),
            (["create", "Asked", "--webview"], 1, "starts with a small letter", None), (["create", "full", "--webview"], 1, "already has files in it", None),
        ]:
            done = subprocess.run([oxy, *words], cwd=temp, env=env, stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=20)
            if done.returncode != code or why not in done.stdout + done.stderr or list(temp.glob("[aA]sked*")):
                raise Exception(f"{words}: exit code {done.returncode}: {(done.stdout + done.stderr)[-300:]}")

    def failing_tools():
        """A `npm` that fails at once, and one that makes a page and then fails to install the packages."""
        tools = temp / "tools"
        tools.mkdir()
        env = {**os.environ, "PATH": f"{tools}:{os.environ['PATH']}"}
        page = "mkdir -p src-webview/src && cd src-webview && touch src/App.vue && echo '<title>Vite</title>' > index.html && echo '{}' > package.json"
        for script, name, why in [("echo no network; exit 7", "no-page", "no network"), (f'[ "$1" = exec ] || {{ echo disk is full; exit 1; }}; {page}', "no-packages", "disk is full")]:
            (tools / "npm").write_text(f"#!/bin/sh\n{script}\n")
            (tools / "npm").chmod(0o755)
            done = subprocess.run([oxy, "create", name, "--vite", "vue"], cwd=temp, env=env, capture_output=True, text=True, timeout=20)
            said = done.stdout + done.stderr
            left = sorted(path.name for path in temp.glob(f"{name}*"))
            if done.returncode != 1 or why not in said or left != ([name] if name == "no-packages" else []):
                raise Exception(f"exit code {done.returncode}, and {left}: {said[-300:]}")
            if left and f"npm install` in {name}/src-webview" not in said:
                raise Exception(f"it does not say how to try again: {said[-300:]}")

    def newer():
        """A `git` that knows a newer Oxy, one that fails and one that hangs. A new app comes with each of them."""
        tools = temp / "git-tools"
        tools.mkdir()
        env = {**os.environ, "PATH": f"{tools}:{os.environ['PATH']}"}
        for name, script, news in [("told", "printf 'a1\\trefs/tags/v0.0.1\\na2\\trefs/tags/v99.0.0\\n'", True), ("failed", "echo no network >&2; exit 128", False), ("hung", "exec sleep 30", False)]:
            (tools / "git").write_text(f"#!/bin/sh\n{script}\n")
            (tools / "git").chmod(0o755)
            began = time.monotonic()
            done = subprocess.run([oxy, "create", name, "--native"], cwd=temp, env=env, capture_output=True, text=True, timeout=20)
            took, said = time.monotonic() - began, done.stdout + done.stderr
            if done.returncode or not (temp / name / "package.blood").exists() or ("Oxy 99.0.0 is out" in said) != news or "no network" in said or took > 6:
                raise Exception(f"{name}: exit code {done.returncode} after {took:.1f} s: {said[-300:]}")
            # A script reads this line, so it has nothing else in it, and nobody waits for the network.
            began = time.monotonic()
            asked = subprocess.run([oxy, "--version"], env=env, capture_output=True, text=True, timeout=20)
            if (asked.stdout, asked.stderr) != (f"oxy {version()}\n", "") or time.monotonic() - began > 2:
                raise Exception(f"{name}: oxy --version says {asked.stdout + asked.stderr}")

    def questions():
        up, enter = b"\x1b[A", b"\r"
        # The last framework is a page without tools. Ctrl+C is no letter of the name.
        for name, keys, code in [("asked", [b"asked", enter, enter, up, enter, enter], 0), ("stopped", [b"stopped", b"\x03"], 1)]:
            pid, screen = pty.fork()
            if pid == 0:
                os.chdir(temp)
                os.environ["TERM"] = "xterm-256color"
                os.execv(oxy, [str(oxy), "create"])
            fcntl.ioctl(screen, termios.TIOCSWINSZ, struct.pack("HHHH", 30, 100, 0, 0))
            seen = read_until_quiet(screen, 3)
            for key in keys:
                os.write(screen, key)
                seen += read_until_quiet(screen, 0.5)
            _, status = wait_for("the end of oxy create", lambda: next((x for x in [os.waitpid(pid, os.WNOHANG)] if x[0]), None), 20)
            os.close(screen)
            made = (temp / name / "src-webview/index.html").exists()
            if os.waitstatus_to_exitcode(status) != code or made != (code == 0) or b"What is the app called?" not in seen:
                raise Exception(f"{name}: exit code {os.waitstatus_to_exitcode(status)}, made: {made}: {seen[-400:]}")

    test("oxy create makes an app with Vite, and its tests pass", vite)
    test("oxy init puts Oxy into a web project, and its tests pass", existing)
    test("oxy create refuses what it cannot make, and leaves nothing behind", refused)
    test("oxy create says why Vite or the packages did not come", failing_tools)
    test("oxy create says when there is a newer Oxy, and needs no network", newer)
    test("the questions in the terminal make an app, and Ctrl+C makes nothing", questions)


def read_until_quiet(screen, seconds):
    """What a program in a terminal writes, until it has been quiet for so long."""
    seen = b""
    while select.select([screen], [], [], seconds)[0]:
        try:
            seen += os.read(screen, 65536)
        except OSError:  # the program has ended
            break
    return seen
