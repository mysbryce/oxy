#!/usr/bin/env python3
"""Opens every example window on Linux and uses it, on a screen of its own. AGENTS.md says what to install.

Name topics to run only those: tests/linux.py native bridge
"""
import importlib
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, __file__.removesuffix(".py"))
import driver

TOPICS = ["counter", "window", "several", "native", "webview", "bridge", "leaks", "desktop", "files", "system", "menu", "titlebar", "dev", "cli", "create", "updates", "react"]

with driver.screen():
    for topic in sys.argv[1:] or TOPICS:
        importlib.import_module(topic).run()
print(f"{driver.failed} failed" if driver.failed else "all window tests passed")
sys.exit(1 if driver.failed else 0)
