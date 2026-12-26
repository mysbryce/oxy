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

## Make everything larger

`zoom` in `oxy.Window` is how large everything in the window is, and `oxy.set_zoom` in `update` changes it while the app runs:

```blood
.Zoom(size) => {
    s.zoom = size
    oxy.set_zoom(size)   // 1.25 is a quarter larger
}
```

It is for all windows of the app, and Oxy does not keep it for the next start, so save it with your settings. In a page this is the real zoom of the browser: `resize` events, `clientX` and `position: fixed` stay right, as they do not with `zoom` in CSS. A page can have 0.25 to 5, and a native window 0.75 to 1.6.

## Your own title bar

`title_bar: false` hides the system's bar. The window can still be moved, resized and snapped to a side. Mark what moves it, and call `oxy.desktop.minimize`, `toggle_maximize` and `close` from your buttons:

```html
<header data-oxy-drag>My app <button onclick="oxy.send('Close')">×</button></header>
```

In a native app, `app-region: drag` in a `.style` file does the same.

The button that makes the window large needs another picture while the window fills the screen. `oxy.on_maximize` sends a message at every change, also when somebody drags the window to the top of the screen:

```blood
provide { oxy.webview.Host, oxy.desktop.DesktopSys } {
    oxy.on_maximize(Msg.Maximized)   // Maximized(bool)
    oxy.webview.run(WINDOW, State {}, change, PAGE)?
}
```

With `serve` there are no messages. Then ask `oxy.desktop.is_maximized()` in a function of the page, after each `resize` event.

## A transparent window

With `transparent: true`, what is behind the window shows wherever the app draws no background.

A native app on Linux can have neither its own title bar nor a transparent window yet, because Blood's `ui` package gives no way to change its window there. [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar) shows both.
