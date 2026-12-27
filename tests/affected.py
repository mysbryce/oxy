#!/usr/bin/env python3
"""Says which window tests a change needs, so that a pull request does not wait for the others.

    python3 tests/affected.py BASE        the topics for each system, for what changed since BASE
    python3 tests/affected.py BASE --all  every topic, as before a release

It follows what the packages use. A file that no rule names needs every topic. A new version number alone needs none.
A release still needs every topic, because the rules cannot know every way in which one part uses another.
Blood's own tests run on Linux for every change outside the website and the texts, because they take only seconds."""
import json
import os
import re
import subprocess
import sys
from fnmatch import fnmatch
from pathlib import Path

ALL = ["counter", "window", "several", "native", "webview", "bridge", "leaks", "desktop", "files", "system", "menu", "titlebar", "dev", "cli", "create", "updates", "react"]
COMMAND = "dev cli create updates react"  # the topics that build new apps with the `oxy` command
# The first rule that fits a path counts. `*` also goes into folders.
RULES = [
    ("*.md", ""), ("tests/select/*", ""), ("site/*", ""), ("brand/*", ""), ("LICENSE*", ""), ("*.gitignore", ""), ("examples/plugin/*", ""),
    (".avrea/*", "counter " + COMMAND), (".github/workflows/*", "counter " + COMMAND), (".github/*", ""), ("tests/*/lanes.*", "counter"), ("tests/windows.ps1", "counter"), ("tests/linux.py", "counter"), ("tests/affected.py", "counter"),
    ("tests/leaks/*", "leaks"), ("tests/updates/*", "updates"), ("tests/attacked/*", "window bridge leaks"), ("tests/threads/*", "native"), ("tests/rows/*", "native"), ("tests/view/*", "bridge"), ("tests/options/*", ""),
    ("tests/windows/apps.ps1", "cli"), ("tests/windows/pack.ps1", "cli"),
    ("tests/*/command.*", COMMAND),
    ("examples/react/*", "react"), ("examples/counter/*", "counter window"), ("examples/windows/*", "several"),
    ("examples/components/*", "native"), ("examples/native/*", "native"), ("examples/webview/*", "webview window"),
    ("examples/desktop/*", "desktop files system menu"), ("examples/titlebar/*", "titlebar"),
    ("pkg/oxy/cli/create/create.blood", "cli create"), ("pkg/oxy/cli/create/*", "create"), ("pkg/oxy/cli/*", COMMAND), ("pkg/oxy/installer/*", "cli updates"), ("pkg/oxy/update/*", "updates"),
    ("pkg/oxy/edit.*", "dev"), ("pkg/oxy/color.blood", "several desktop"), ("pkg/oxy/*/color.c", "several desktop system"), ("tests/linux/portal.c", "desktop"), ("tests/linux/drag.c", "files"), ("pkg/oxy/*file.*", "files counter"), ("pkg/oxy/*drop.c", "files"),
    # `cli` tests that `oxy test` keeps away from what the app has saved.
    ("pkg/oxy/files/*", "bridge leaks"), ("pkg/oxy/desktop/*", "desktop system menu titlebar cli"),
    # New apps, and the React example, call these two, and `blood check` does not see them.
    ("pkg/oxy/native/package.blood", "counter window several native desktop files system menu titlebar dev cli"),
    ("pkg/oxy/native/native.blood", "counter window several native desktop files system menu titlebar dev cli"),
    ("pkg/oxy/webview/webview.blood", "counter window several webview bridge leaks desktop files system menu titlebar dev cli react"),
    ("pkg/oxy/style/*", "native titlebar dev cli"), ("pkg/oxy/native/*", "counter window several native desktop files system menu titlebar"),
    ("pkg/oxy/webview/*", "counter window several webview bridge leaks desktop files system menu titlebar dev"),
    ("pkg/oxy/release*.blood", "updates"), ("pkg/oxy/*link*.*", "counter window files updates"),
]


def topics(path, system):
    """What a change of this file needs on `windows` or `linux`."""
    other, folder = {"windows": ("linux", "linux"), "linux": ("windows", "win")}[system]
    if path == "tests/linux/cli.py" and system == "windows":
        return {"cli"}  # its page and test for `oxy test` run there too
    if fnmatch(path, f"pkg/*/{folder}/*") or re.match(rf"tests/{other}(/|\.)", path):
        return set()
    own = re.match(rf"tests/{system}/(\w+)\.\w+$", path)
    if own and own[1] in ALL:
        return {own[1]}
    return set(next((needs.split() for pattern, needs in RULES if fnmatch(path, pattern)), ALL))


def is_small(line):
    """Whether a changed line, with its `+` or `-`, only has the package's version or the members of the workspace."""
    return bool(re.match(r'. *(const )?version(: str =|:) "[\d.]+",?$|. *members: \[', line, re.I))


def changed(base):
    """The files that changed since `base`, without those where only the version or the list of members is new."""
    def git(*words):
        return subprocess.run(["git", *words], check=True, capture_output=True, encoding="utf-8").stdout
    files = []
    for path in git("diff", "--name-only", "--no-renames", base).splitlines():
        lines = [x for x in git("diff", "-U0", base, "--", path).splitlines() if re.match(r"[+-](?![+-]{2} )", x)]
        if not lines or not all(is_small(x) for x in lines):
            files.append(path)
    # Another package in the lock file comes from a `package.blood`, which has its own rule.
    return [x for x in files if x != "package.lock" or not any(y.endswith("package.blood") for y in files)]


def jobs(files):
    """Whether Blood's own tests and those of the website have to run. `None` is for every file, as before a release."""
    website = ["site/*", "brand/*.png", ".avrea/*", ".github/workflows/*", "tests/linux/lanes.sh", "tests/linux/Dockerfile", "tests/affected.py"]
    return {
        "blood": not files or any(f.endswith(".blood") or not fnmatch(f, "site/*") and not f.endswith(".md") for f in files),
        "website": files is None or any(fnmatch(f, x) for f in files for x in website),
    }


def check():
    for folder, end in ("windows", "ps1"), ("linux", "py"):
        files = {x.stem for x in Path(__file__).parent.joinpath(folder).glob(f"*.{end}")}
        # On Windows, `pack` runs together with `cli`.
        assert files - {"driver", "command", "lanes", "apps", "pack"} == set(ALL), f"the topics in tests/{folder} are not the ones in ALL"
        # A run without arguments uses the list in the program itself.
        program = Path(__file__).with_name(f"{folder}.{end}").read_text(encoding="utf-8")
        assert ", ".join(ALL) in re.sub("['\"]", "", program), f"the topics in tests/{folder}.{end} are not the ones in ALL"
    assert {x for _, needs in RULES for x in needs.split()} == set(ALL), "a rule has an unknown topic, or a topic has no rule"
    assert topics("pkg/oxy/webview/win/rules.c", "linux") == set() != topics("pkg/oxy/webview/win/rules.c", "windows")
    assert jobs(["site/pictures/examples.blood"]) == {"blood": True, "website": True} and jobs(["site/src/page.tsx", "site/content/en/style.md"]) == {"blood": False, "website": True}
    assert topics("pkg/oxy/window.blood", "linux") == topics("a new file", "windows") == topics("tests/linux/driver.py", "linux") == set(ALL)
    assert topics("pkg/oxy/webview/linux/color.c", "linux") == {"several", "desktop", "system"}
    assert "system" in topics("pkg/oxy/desktop/link.blood", "linux") and topics("tests/linux/cli.py", "windows") == {"cli"}
    assert is_small('-    version: "0.7.9"') and is_small('+const VERSION: str = "0.7.9"') and is_small('+    members: ["a"]')
    assert not is_small('+    toolchain: "0.0.25"') and not is_small('+    deps: [Dep { name: "x", version: "1.0.0" }]')
    assert jobs(["site/src/page.tsx"]) == {"blood": False, "website": True} and jobs(["pkg/oxy/link.blood"]) == {"blood": True, "website": False}
    assert jobs([".avrea/workflows/ci.yml"]) == jobs(None) == {"blood": True, "website": True} and jobs([]) == {"blood": True, "website": False}
    assert topics("pkg/oxy/cli/create/create.blood", "windows") == {"cli", "create"} and topics("pkg/oxy/cli/create/vite.blood", "linux") == {"create"}
    assert set(COMMAND.split()) <= topics(".avrea/workflows/ci.yml", "linux") and "react" in topics("pkg/oxy/webview/webview.blood", "windows")
    assert topics("tests/linux/menu.py", "linux") == {"menu"} and topics("tests/linux.py", "windows") == set()


check()
files = None if "--all" in sys.argv else changed(sys.argv[1])
need = {s: [t for t in ALL if files is None or any(t in topics(f, s) for f in files)] for s in ("windows", "linux")}
for system, names in need.items():
    print(f"{system}: {' '.join(names) or 'no window tests'}")


if "GITHUB_OUTPUT" in os.environ:
    # The tests of the `oxy` command take as long as all the others together, so they get a machine of their own.
    parts = {"apps": [t for t in need["windows"] if t not in COMMAND.split()], "command": [t for t in need["windows"] if t in COMMAND.split()]}
    machines = [{"part": part, "topics": " ".join(names + ["pack"] * ("cli" in names))} for part, names in parts.items() if names]
    if machines:
        machines[0]["first"] = True  # it also runs Blood's own tests
    with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as out:
        out.write(f"windows={json.dumps(machines)}\nlinux={' '.join(need['linux'])}\n")
        out.write("".join(f"{name}={str(needed).lower()}\n" for name, needed in jobs(files).items()))
        # The names of the lanes on our own computers, see `lanes.ps1` and `lanes.sh`. On Windows, some topics share one.
        extra = [name for name, job in (("unit", "blood"), ("website", "website")) if jobs(files)[job]]
        shared = {"leaks": "bridge", "window": "screen", "system": "screen", "menu": "screen", "titlebar": "screen"}
        out.write(f"windows_lanes={' '.join(dict.fromkeys([shared.get(t, t) for t in need['windows']] + ['unit'] * jobs(files)['blood']))}\n")
        out.write(f"linux_lanes={' '.join(need['linux'] + extra)}\n")
