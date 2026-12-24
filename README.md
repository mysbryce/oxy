<h1><img src="brand/banner.png" alt="Oxy: desktop apps, built with Blood" width="100%"></h1>

A lightweight, cross-platform desktop application framework built with [Blood](https://blood-lang.org/).

> **Oxy is not ready for real apps yet.** You can try it on Windows, and on Linux with a web page. See the [plan](PLAN.md) for what comes next.

> **This is an AI-driven project.** AI agents write the code and docs, and a human maintainer directs the work. The agents follow [AGENTS.md](AGENTS.md).

## What it will do

Build a desktop app for Windows, macOS and Linux, and choose how to make its interface:

| | Native | Webview |
|---|---|---|
| You write | Blood | HTML, CSS and JavaScript, with any web tools you like |
| Windows | Direct3D 12 | WebView2 |
| macOS | Metal | WKWebView |
| Linux | Vulkan | WebKitGTK |

The native front end uses Oxy's own components, drawn by Blood's `pkg/ui`. The webview front end uses the webview already on the system. Neither one adds a browser to your app.

Blood is in early pre-alpha, and its Windows support is experimental. Expect breaking changes.

## Try it

1. Install Blood and the tools it needs.
   - Windows: follow [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md).
   - Linux (Ubuntu 24.04 or similar): follow the [Blood README](https://github.com/anomalyco/blood#readme), then run `sudo apt install clang libwebkitgtk-6.0-dev`.
2. Build the `oxy` command, then put it in a folder that is on your `PATH`. On Linux, leave out `.exe`:

   ```sh
   git clone https://github.com/mysbryce/oxy
   cd oxy
   blood pkg fetch
   blood build oxy.cli.main --release -o oxy.exe
   ```

3. Make an app and run it:

   ```sh
   oxy new my-app
   cd my-app
   oxy dev
   ```

`oxy new my-app --webview` makes an app that shows a web page. On Linux, use this one: a [bug in Blood](https://github.com/anomalyco/blood/issues/229) stops native apps there for now. [`oxy build`](#give-your-app-to-people) makes the app and its installers.

Every app has these without any setup:

- Opening the app again shows the window that is open already. `one_window: false` in `oxy.Window` turns this off.
- The window comes back where it was, and as large as it was. On Linux only its size comes back.
- The developer tools open with F12 or the page's menu while you make the app, and not in the app that `oxy build` made.
- `AGENTS.md` tells an AI agent the commands, the files and how to add something, so that it can work in your app right away.

A native app on Linux does not have the first two yet, because `pkg/ui` gives no way to change its window there.

### Give your app to people

`oxy build` makes the release version in the folder `release`. It needs no other tools:

| | Windows | Linux |
|---|---|---|
| Installer with a window | `my-app-1.0.0-setup.exe` | |
| Installer | `my-app-1.0.0.msi` | `my-app_1.0.0_amd64.deb` |
| Portable: unpack it and start the app | `my-app-1.0.0-portable.zip` | `my-app-1.0.0-amd64.tar.gz` |
| Only the app, in a folder | `my-app/` | `my-app/` |

To make only one of them, name it: `oxy build setup`, `msi`, `deb` or `portable`. Each system makes its own files, so run it once on Windows and once on Linux.

- The version is `version` in `package.blood`. A newer installer takes the place of the older app, and an older one refuses.
- `oxy.json` has what people see: `title`, `publisher` and `description`.
- `icon.png`, 256 x 256 pixels, next to `package.blood`, is the picture of the app: on its window, in the tray and in the list of apps.
- On Windows, the app is installed for one person, so nobody has to be an administrator.

`setup.exe` is the file to put on your website: it shows a window, installs the app and opens it. The `.msi` has the same app inside, for companies that install it on many computers. To change the window, run `oxy installer`. It makes the folder `installer/`, an Oxy app of its own with the same front end as yours. Start it with `oxy dev`, change what you like, and the next `oxy build` uses it.

Oxy does not sign the files yet, so Windows warns people before it starts a new app that it does not know.

### Let your app update itself

An installed app can load its next version, check that it came from you, and replace itself. The files can be on any web server, or in your GitHub releases.

1. Run `oxy key` once in the app's folder. It makes the key that signs your versions and shows two lines for `oxy.json`: the address of your files and the public half of the key. Keep a copy of the key. Without it, the apps that people have cannot update.
2. Add a `Dep` on `oxy.update` in `package.blood`, written like the one on `oxy.desktop`.
3. Give the updates a place in the state and in the messages:

```blood
@derive(std.Json) pub struct State { updates: oxy.update.State = oxy.update.State {} }
@derive(std.Json) pub enum Msg { Update(oxy.update.Msg) }

fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys, oxy.update.UpdateSys } {
    match msg {
        .Update(m) => oxy.update.update(mut s.updates, move m, UPDATES, Msg.Update)
    }
}
```

`oxy build` writes `UPDATES`, and `main` provides `oxy.update.UpdateSys`. The message `.Update(.Check)` looks for a new version, and `.Update(.Install)` installs it. To look at every start, call `oxy.send(Msg.Update(.Check))` in `main` before `run`. `s.updates.step` says what to show: `Checking`, `Newest`, `Ready`, `Loading` or `Failed`.

For each version, raise `version` in `package.blood`, run `oxy build` on each system, and put the installers and the `update-*.json` files at the address. On Linux the app updates only when it was installed from the `.deb`, and the system asks for a password.

### Open your app from a link

With `"links": "my-app"` in `oxy.json`, the installed app opens links such as `my-app://open?id=5`. Call `oxy.on_link` in `main` before `run`, and `update` gets each link as a message:

```blood
oxy.on_link("my-app", Msg.Link)    // for `Link(str)` in `Msg`
```

If the app is open already, it gets the link too, and no second one starts. Any website can make such a link, so check what is in it before you use it.

### Use components

A native app is a tree of elements, made with `o`. Their names are those of HTML, their props are those of React, and Oxy adds the components that most apps need:

```blood
o.card(.{}, [
    o.field("Name", o.input(.{ value: s.name.clone() }).onChange(Msg.Name), "Other people see it."),
    o.field("Country", o.select(.{ value: s.country.clone() }, [o.option("Japan", .{ value: "jp" }), o.option("Thailand", .{ value: "th" })]).onChange(Msg.Country)),
    o.button("Save", .{ variant: "outline" }).onClick(.Save),
])
```

| | Components |
|---|---|
| Buttons | `button` with the variants `secondary`, `outline`, `ghost`, `danger` and `link`, `button_group`, `toggle`, `toggle_group` |
| Forms | `field`, `input` (text, checkbox, switch, radio button, slider), `input_group`, `select`, `combobox`, `radio_group`, `calendar`, `date_picker` |
| Pages | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details` |
| Content | `card`, `item`, `table`, `badge`, `avatar`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `kbd`, `code`, `a`, and `i` for symbols |
| In front of the window | `dialog`, also at a side of the window, `menu`, `popover`, `toasts`, `command`, and `title` on any element for a tooltip |

An element with an `onChange` gets the `value` of the button or option in it that somebody clicks, so tabs, menus and radio buttons need one message for the whole group. Menus and popovers remember by themselves whether they are open. They close with Escape, and the arrow keys move in a menu.

Every part of a component is an element that a `.style` file can change:

```css
.oxy-card { background: #1b1430; border-radius: 0 }
button[variant=brand] { background: rebeccapurple }
```

A component of your own is a function that returns an element. [`examples/components`](examples/components) shows all of ours. There is no text field with several lines yet, because `pkg/ui` does not send the keyboard to one.

### Use the system

The functions in `oxy.desktop` need no setup, and both front ends use the same ones. Call them from `update`:

```blood
fn update(mut s: State, move msg: Msg) needs { oxy.desktop.DesktopSys } {
    match msg {
        .Copy => oxy.desktop.write_clipboard(s.text) catch { e => oxy.desktop.log(WINDOW, "$e") }
        .Start => oxy.desktop.shortcut("Ctrl+Shift+K", Msg.Copy) catch { e => oxy.desktop.log(WINDOW, "$e") }
    }
}
```

| | Functions |
|---|---|
| Files | `open_file`, `open_folder`, `save_file` |
| Settings that stay after the app closes | `save_settings`, `load_settings` |
| Passwords and tokens, encrypted | `save_secret`, `load_secret`, `delete_secret` |
| Clipboard | `write_clipboard`, `read_clipboard` |
| Other programs | `open_link`, `open_path` |
| A shortcut that works in every program | `shortcut`, `remove_shortcut` |
| Menus: a bar in the window, one at the mouse, and an icon in the tray | `set_menu`, `show_menu`, `set_tray` |
| Start with the computer | `start_with_computer`, `starts_with_computer` |
| Notifications and a log file | `notify`, `log` |
| Your own title bar | `minimize`, `toggle_maximize`, `close` |

`oxy.send(Msg.Start)` sends a message to `update` from your own code. Call it in `main`, before `run`, for what the app does when it starts. `oxy.send_after(1000, Msg.Tick)` sends it a second later.

A webview's page gets the whole state, so do not put a password or a token in it. Load it in `update`, where the app uses it. On Linux it needs a keyring, such as GNOME Keyring or KWallet; without one, `save_secret` fails and saves nothing.

A menu is a list of lines, and each one sends a message:

```blood
oxy.desktop.set_menu([
    oxy.desktop.submenu("File", [
        oxy.desktop.item("Save", Msg.Save)
        oxy.desktop.item("Large text", Msg.Large).checked(s.large)
        oxy.desktop.separator()
        oxy.desktop.item("Quit", Msg.Quit)
    ])
])?
```

A native app on Linux has only the tray icon for now. GNOME shows tray icons only with its AppIndicator extension, which Ubuntu has.

On Linux, shortcuts work only with X11, because Wayland does not allow them. `examples/desktop` uses all of these except the title bar, which `examples/titlebar` has.

### Open another window

```blood
const SETTINGS: oxy.Window = oxy.Window { id: "settings", title: "Settings", width: 320.0, height: 220.0 }

fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys } {
    match msg {
        .Settings => oxy.open_window(SETTINGS)
        .Done => oxy.close_window("settings")
    }
}
```

All windows show the same state, and a change in one of them shows in the others at once. Each one has the same `view` or the same page, which looks at the window's `id`:

- Native: `if o.window == "settings" { ... }` in `view`.
- Webview: `if (oxy.window === "settings")` in the page. It can also go to another file: `location.replace("settings.html")`.

A window that is open already comes to the front, except in a native app on Linux. The app ends when its own window closes. In a test, `.Window("settings")` does the next steps in that window. See `examples/windows`.

### Say what a page may do

A page can do nothing that the app's Blood code does not list. The lists are part of the program, so a page cannot change them.

**Functions.** The page reaches only the names in the `match` that you give to `oxy.webview.serve`. With `oxy.webview.run`, it sends only the messages in your enum.

**Websites.** The page loads from, sends to and goes to the listed websites, and its own files. Without a list, it reaches no other computer at all:

```blood
const WINDOW: oxy.Window = oxy.Window { id: "my-app", title: "My app", websites: ["https://api.example.com"] }
```

A WebSocket needs a line of its own, such as `wss://live.example.com`. WebRTC is always off. When you list a website, Windows keeps two small gaps, because Chromium has no rule for them: a script in the page can prefetch an address on any website or open an early connection to it, and a worker that is one of the app's own files has no limits. So do not put code in the page that you do not trust.

**Folders.** When the page sends the name of a file, ask `oxy.files` for its path. The name never leads out of the folder, not with `..`, a full path, a link or a special name of Windows:

```blood
let notes = oxy.files.folder("notes")?
let path = notes.file(name)?   // fails with `Refused.BadName`
```

### Use a plugin

A plugin is a Blood package that adds functions to your app. Add one with the permissions that it needs, such as `Env` for environment variables. Blood refuses a plugin that needs more than you allow:

```sh
blood pkg add github:mysbryce/oxy-plugin-example@cd829e26b3feb6f16f1e4777cda3219c14ecae9a --name computer --caps Env
```

Then name each function that the page may call. The page cannot reach the plugin's other functions:

```blood
match call.name {
    "computer.name" => call.attempt { _: std.json.Value => try computer.name() }
    _ => call.not_allowed()
}
```

`attempt` is for functions that can fail, and `handle` is for the others. The app's `main` provides what the function needs, here `std.sys.SystemEnv`. An app that uses `run`, native or webview, calls the plugin from `update`. [`examples/plugin`](examples/plugin) is a complete app.

`websites` limits the page, not the plugin: a plugin with the permission `Net` can reach any website. A plugin that needs `--allow-ffi` contains C code, which no permission limits, so add it only when you trust its author.

To make a plugin, copy [oxy-plugin-example](https://github.com/mysbryce/oxy-plugin-example). A plugin does not need Oxy.

### Test your app

`oxy test` runs the tests in the app's `*_tests.blood` files. A new app has one of each kind:

```blood
// A unit test calls the app's own functions.
test "Add counts up" {
    let s = State {}
    update(mut s, .Add)
    assert s.count == 1
}

// An end-to-end test opens the real window, and uses it as a person would.
test "the buttons change the number" {
    provide { oxy.webview.Host } {
        oxy.webview.check(WINDOW, State {}, update, PAGE, [
            .See("Count: 0"), .Click("Add"), .See("Count: 1"), .Click("Reset"), .See("Count: 0")
        ])?
    }
}
```

The steps are `.Click(name)`, `.Type(field, text)`, `.See(words)` and `.Gone(words)`. Each one waits up to five seconds. A control's name is what a screen reader says. A native app uses `oxy.native.check` with the same steps, and a page that calls functions through `serve` uses `oxy.webview.check_serve`. A test never sees or changes the data that the page saved in the real app.

`oxy test -k buttons` runs only the tests with `buttons` in their name. The windows need a screen, so on a Linux server use `xvfb-run oxy test`.

### Use a web tool

A webview app keeps its Blood code and its page in two folders:

```text
my-app/
  src-oxy/        main.blood, oxy.json, package.blood, icon.png
  src-webview/    the page: a plain index.html, or a whole project of your web tool
```

Run `oxy` in `my-app/`. To use a tool such as Vite, put its project in `src-webview/` and name its commands in `src-oxy/oxy.json`. Only `page` is needed. Paths start at `src-oxy/`, and the commands run in `src-webview/`:

```json
{
  "page": "../src-webview/dist",
  "dev": "npm run dev",
  "devUrl": "http://localhost:5173",
  "build": "npm run build",
  "types": "../src-webview/src/oxy.d.ts"
}
```

`oxy dev` and `oxy test` run `dev`, wait for `devUrl` and show it. `oxy build` runs `build` and copies the folder `page` next to the program.

`types` is for TypeScript. `oxy` reads `State` and `Msg` in your Blood code and writes their types into that file each time it runs the app, so the editor knows every field and message:

```ts
oxy.send({ Rename: "Ann" });            // in Blood: Rename(str)
oxy.send({ Renam: "Ann" });             // error: not assignable to parameter of type 'Msg'
oxy.onState((state) => state.tasks);    // Task[]
```

When `build` runs `tsc`, such a mistake stops `oxy build`. An app that uses `serve` has no `State` or `Msg`, so its file only describes `oxy.call`. [`examples/react`](examples/react) is a whole app made with Vite, React and TypeScript.

## Documents

- [Plan](PLAN.md): what we are building, in order
- [Changelog](CHANGELOG.md): what changed in each version
- [Glossary](GLOSSARY.md): what our words mean
- [Contributing](CONTRIBUTING.md): how to help
- [Code of conduct](CODE_OF_CONDUCT.md): how we treat each other
- [Security](SECURITY.md): how to report a security problem

## Thanks

- [Blood](https://github.com/anomalyco/blood), the language that Oxy is written in, and its `ui` package, which draws native apps
- [crip](https://github.com/drj613/crip) by [drj613](https://github.com/drj613), which attacks our code before every release: it makes every call to the disk fail, one at a time
- [Doto](https://github.com/oliverlalan/Doto) and [Geist](https://github.com/vercel/geist-font), the fonts of the installer's window, under the SIL Open Font License

## License

Oxy is licensed under either of these, at your choice:

- [MIT](LICENSE-MIT)
- [Apache License 2.0](LICENSE-APACHE-2.0)
