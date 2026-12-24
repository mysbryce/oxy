"""The `oxy` command for the topics that use it, and this working copy in a Git repository, from which new apps get Oxy."""
import os
import re
import subprocess

from driver import ROOT, build, run as shell, temp

GITHUB = "https://github.com/mysbryce/oxy"


def version():
    return re.search(r'version: "(.+?)"', (ROOT / "pkg/oxy/package.blood").read_text())[1]


def copy_repository():
    """New apps get Oxy from GitHub. This one gets this working copy instead, from a Git repository made of its files."""
    copy = temp / "oxy-copy"
    files = shell("git", "ls-files", "-z", "--cached", "--others", "--exclude-standard", cwd=ROOT).split("\0")
    copy.mkdir()
    subprocess.run(["tar", "cf", temp / "copy.tar", *(f for f in files if f and (ROOT / f).is_file())], cwd=ROOT, check=True)
    subprocess.run(["tar", "xf", temp / "copy.tar"], cwd=copy, check=True)
    for command in ["init -q -b main", "add -A", "-c user.name=test -c user.email=test@localhost commit -q -m copy", f"tag v{version()}"]:
        subprocess.run(["git", *command.split()], cwd=copy, check=True)
    return copy


def from_copy(manifest):
    """Lets a new app get Oxy from the copy."""
    text = manifest.read_text()
    if GITHUB not in text:
        raise Exception("the app does not get Oxy from GitHub")
    manifest.write_text(text.replace(GITHUB, f"file://{temp / 'oxy-copy'}"))


def prepare():
    """The command, and the copy. Several topics can ask for them."""
    os.environ["BLOOD_PKG_ALLOW_LOCAL"] = "1"
    copy = temp / "oxy-copy"
    return build("oxy.cli.main"), copy if copy.exists() else copy_repository()
