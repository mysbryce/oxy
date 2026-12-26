# Use the system

`oxy.desktop` has what a page or a window cannot do by itself: files, notifications, menus, the tray and more. Both front ends use the same functions, and new apps can call them right away from `update`.

```blood
fn update(mut s: State, move msg: Msg) needs { oxy.desktop.DesktopSys } {
    match msg {
        .Copy => oxy.desktop.write_clipboard(s.text) catch { e => oxy.desktop.log(WINDOW, "$e") }
    }
}
```

Most of them can fail, so say what happens then, as `catch` does here.

## What there is

| For | Functions |
|---|---|
| Ask for a file or a folder | `open_file`, `open_folder`, `save_file` |
| Keep settings until the next start | `save_settings`, `load_settings` |
| Keep a password or a token, encrypted | `save_secret`, `load_secret`, `delete_secret` |
| Clipboard | `write_clipboard`, `read_clipboard` |
| Open something in another program, or show where a file is | `open_link`, `open_path`, `reveal` |
| A shortcut that works in every program | `shortcut`, `remove_shortcut` |
| Menus and the tray | `set_menu`, `show_menu`, `set_tray` |
| Progress and a number in the taskbar | `set_progress`, `set_badge` |
| Start when the person signs in | `start_with_computer`, `starts_with_computer` |
| Notifications and a log file | `notify`, `log` |
| Buttons of your own title bar | `minimize`, `toggle_maximize`, `is_maximized`, `close` |

`blood show oxy.desktop.open_file` explains one of them.

## Ask for a file

```blood
.Open => {
    let picked = oxy.desktop.open_file(.{ extensions: ["txt", "md"] }) catch { _ => .None }
    if picked is .Some(path) { s.path = path.clone() }
}
```

The app waits until the person answers. `.None` means that they cancelled.

## Open files with the app

People drop a file on the window, or double-click it. Call this in `main`, before `run`, and `update` gets the path of each file as a message:

```blood
oxy.on_file(Msg.File)    // for File(str) in Msg
```

For the double click, write the extensions of your files in `oxy.json`, such as `"files": ["note"]` for `list.note`. The installed app is then one of the programs for them, and nobody loses the program they have chosen before. When the app is open already, it gets the file, and no second one starts.

A page cannot send this message itself, so its path is always one that a person has chosen. On Windows, a page can keep a dropped file with `preventDefault`. On Linux, the app always gets it.

## Menus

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

`show_menu` takes the same lines and opens them at the mouse. `set_tray(WINDOW, lines)` puts them on an icon in the tray. After a change to a check mark, call the function again.

## Stay in the tray

With `close_to_tray: true` in `oxy.Window`, closing the window only hides it, and the app keeps running:

```blood
const WINDOW: oxy.Window = oxy.Window {
    id: "notes"
    title: "Notes"
    close_to_tray: true
}

// In `update`
.Start => oxy.desktop.set_tray(WINDOW, [
    oxy.desktop.item("Open", Msg.Open)
    oxy.desktop.item("Quit", Msg.Quit)
])?
.Open => oxy.open_window(WINDOW)
.Quit => oxy.close_window(WINDOW.id)
```

The app needs an icon in the tray for this. Without one, closing the window ends the app, because nobody could open it again. On Windows, a click on the icon also shows the window.

## Show progress in the taskbar

The app's button in the taskbar can show how far some work is, so that people see it while they use another app. It can also have a small number, such as how many messages are new:

```blood
.Loaded(part) => oxy.desktop.set_progress(WINDOW, .At(part)) // from 0.0 to 1.0
.Finished => {
    oxy.desktop.set_progress(WINDOW, .None)
    s.unread = s.unread + 1
    oxy.desktop.set_badge(WINDOW, s.unread)
}
```

`.Running` is for work that nobody knows the length of, and `.Failed` makes the button red. `0` takes the number away. On Windows, the number stops at 99.

## Differences on Linux

- Shortcuts work only with X11, because Wayland does not allow them.
- Secrets need a keyring, such as GNOME Keyring or KWallet. Without one, `save_secret` fails and saves nothing.
- GNOME shows tray icons only with its AppIndicator extension. Ubuntu has it.
- A native app does not get files that somebody drops on its window, and each double click opens another window.
- A native app ends when its window closes, also with `close_to_tray`.
- `reveal` selects the file only when the file manager can do that, as those of GNOME and KDE can. Otherwise it opens the folder.
- Progress and the number appear only in a dock that knows them, such as the ones of Ubuntu and KDE, and only for an app that was installed from its `.deb`.
