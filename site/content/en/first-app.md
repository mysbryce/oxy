# Your first app

In a few minutes you make a counter, change it, and test it. Choose how your app looks first, because that decides what `oxy create` makes.

| | Native | Webview |
|---|---|---|
| You write the window in | Blood | HTML, CSS and JavaScript |
| It is drawn by | Oxy, on the graphics card | the webview of the system |
| Choose it for | small, fast tools | pages you have already, or web libraries |
| Works on | Windows | Windows and Linux |

## Make it

```sh
oxy create
```

It asks for the name and how the window is made. For a web page it also asks for the framework, the language and the package manager. In a script, or when an AI agent does it, say so in the command, and it asks nothing:

```sh
oxy create my-app --native           # Oxy's own components
oxy create my-app --webview          # a web page without other tools
oxy create my-app --vite react-ts    # with Vite, React and TypeScript
```

`oxy new` is the same command. A native app has all its files in one folder. A webview app keeps the Blood code and the page apart:

```text
my-app/                     my-app/
  main.blood                  src-oxy/
  main_tests.blood              main.blood
  app.style                     main_tests.blood
  oxy.json                      oxy.json
  package.blood                 package.blood
  icon.png                      icon.png
                              src-webview/
                                index.html
                                style.css
```

## Run it

```sh
cd my-app
oxy dev
```

`oxy dev` opens the app and ends when you close the window. It builds only what changed since last time.

## Change it

Every app has a state, messages, and an `update` that changes the state. Add a button that takes one away. In `main.blood`, add a message and say what it does:

```blood
@derive(Copy, std.Json) pub enum Msg { Add, Less, Reset }

fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys, oxy.desktop.DesktopSys } {
    match msg {
        .Add => s.count = s.count + 1
        .Less => if s.count > 0 { s.count = s.count - 1 }
        .Reset => s.count = 0
    }
}
```

Then send the message from the window. In a native app, add a line to `view` in `main.blood`:

```blood
o.button("Less").onClick(.Less),
```

In a webview app, add this to `src-webview/index.html`:

```html src-webview/index.html
<button onclick="oxy.send('Less')">Less</button>
```

## Test it

A test opens the real window and uses it as a person would. Add this to `main_tests.blood`, and run `oxy test`. This one is for a native app. In a webview app, copy the test that is there already and change its steps.

```blood main_tests.blood
test "Less takes one away" {
    provide { oxy.native.Host, oxy.desktop.DesktopSys } {
        oxy.native.check(WINDOW, State {}, update, view, [
            .Click("Add"), .Click("Less"), .See("Count: 0")
        ], STYLE)?
    }
}
```

## Give it to somebody

```sh
oxy build
```

The folder `release` now has the app, an installer and a portable version. [Make installers](installers.md) says more.

An AI agent can work in your app too: `AGENTS.md` tells it the commands and the files.
