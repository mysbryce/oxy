# Test your app

Tests are part of Blood and Oxy, so you install nothing. `oxy test` runs every test in the `*_tests.blood` files.

## Test a function

`update` is a normal function. A test calls it and looks at the state:

```blood state/state_tests.blood
test "Add counts up" {
    provide { oxy.WindowSys, oxy.desktop.DesktopSys } {
        let s = State {}
        update(mut s, .Add)
        assert s.count == 1
    }
}
```

## Test the whole app

An end-to-end test opens the real window and uses it with real clicks and keys:

```blood tests/window_tests.blood
test "the buttons change the number" {
    provide { oxy.webview.Host, oxy.desktop.DesktopSys } {
        oxy.webview.check(WINDOW, State {}, update, PAGE, [
            .See("Count: 0"), .Click("Add"), .See("Count: 1"), .Click("Reset"), .See("Count: 0")
        ])?
    }
}
```

A native app uses `oxy.native.check` in the same way, with its `view` and `STYLE`. An app with `serve` uses `oxy.webview.check_serve`.

| Step | What it does |
|---|---|
| `.Click("Add")` | clicks a control, also a checkbox |
| `.RightClick("notes.txt")` | clicks something with the right mouse button |
| `.Type("Name", "Ann")` | replaces the text in a field, or chooses in a `<select>` of a page |
| `.Type("Message", "Hi\n")` | does that, and then presses Enter |
| `.See("Saved")` | waits until these words are in the window |
| `.Gone("Loading")` | waits until they are gone |
| `.Window("settings")` | does the next steps in another window |

A control's name is what a screen reader says: its words, its label or its `aria-label`. Each step waits up to five seconds, so you never write a pause. When one fails, the test says which step it was and what the window showed:

```text
step 3: the window shows "Count: 2 Add Reset", and not "Count: 1"
```

## Good to know

- `oxy test -k buttons` runs only the tests with that word in their name.
- A test has its own data, so it never changes what the real app saved.
- Nobody can answer a file dialog in a test, so the dialog gives `.None`, as if the person had cancelled.
- Tests need a screen. On a Linux server, use `xvfb-run oxy test`.
- A window is never larger than the screen. A test says so when a control does not fit.
- What `main` does before `run`, such as `oxy.on_maximize`, happens in a test only when the test does it too.
- Blood stops a test after 30 seconds. `@timeout(ms: 120000)` in the line above a long `test` gives it more time.
- `.See` reads your page, and never the website in an `oxy.webview.View`.
