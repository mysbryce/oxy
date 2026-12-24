# Windows

`oxy.Window` says what a window is. Only `id` and `title` are needed.

```blood
const WINDOW: oxy.Window = oxy.Window { id: "my-app", title: "My app", width: 800.0, height: 600.0 }
```

These work without any setup:

- Opening the app again shows the window that is open already.
- The window comes back where it was, and as large as it was. On Linux only its size comes back.

## Open another window

```blood
const SETTINGS: oxy.Window = oxy.Window { id: "settings", title: "Settings", width: 320.0, height: 220.0 }

fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys } {
    match msg {
        .Settings => oxy.open_window(SETTINGS)
        .Done => oxy.close_window("settings")
    }
}
```

All windows show the same state, and a change in one shows in the others at once. Each has the same `view` or page, which looks at the `id`:

| | How it knows |
|---|---|
| Native | `if o.window == "settings" { ... }` in `view` |
| Webview | `if (oxy.window === "settings")` in the page |

A page can also go to another file: `location.replace("settings.html")`. The app ends when its first window closes.

## Your own title bar

`title_bar: false` hides the system's bar. The window can still be moved, resized and snapped to a side. Mark what moves it, and call `oxy.desktop.minimize`, `toggle_maximize` and `close` from your buttons:

```html
<header data-oxy-drag>My app <button onclick="oxy.send('Close')">×</button></header>
```

In a native app, `app-region: drag` in a `.style` file does the same.

## A transparent window

With `transparent: true`, what is behind the window shows wherever the app draws no background.

A native app on Linux has none of this yet, because Blood's `ui` package gives no way to change its window there. [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar) shows both.
