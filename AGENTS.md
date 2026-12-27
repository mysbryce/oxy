# AGENTS.md

This file provides guidance to coding agents working in this repository.

## Project

Oxy: "A lightweight, cross-platform desktop application framework built with Blood." It fills the same role as Tauri or Electron, with [Blood](https://blood-lang.org/) as the implementation language.

An Oxy app picks one of two front ends:

1. **Webview:** HTML/CSS/JS in the operating system's webview, as Tauri does: WebView2 on Windows, WKWebView on macOS, WebKitGTK on Linux. Do not bundle a browser engine. App developers choose their own web tools (React, Vue, Tailwind, Vite or none). Oxy only loads the result: a folder of built files, or a local dev server address during development. Never require a framework, bundler or package manager, and never apply Oxy's style files or element names here.
2. **Native:** Oxy's own component library, built on Blood's `pkg/ui` and drawn entirely by it, with no webview or HTML involved.

The framework's color theme is blue and dark grey. The docs website uses the same theme. It should share the mood of https://blood-lang.org/ (near-black, technical, dithered art) without copying its layout or look. The approved design is `design/palette.html`. Git ignores that folder, so the file may be missing in a fresh clone.

| Token | Hex | Use |
|---|---|---|
| `bg` | `#090A0C` | page |
| `surface` | `#0F1114` | window body |
| `raised` | `#16191E` | title bars, inputs, notes |
| `divider` | `#23272E` | decorative lines |
| `control-border` | `#666E7C` | control outlines |
| `text` | `#E6E8EC` | main text |
| `text-muted` | `#8F96A3` | secondary text |
| `primary` | `#12329A` | button fill, selection |
| `primary-hover` | `#1740C4` | button hover |
| `primary-pressed` | `#0E2775` | button pressed |
| `accent` | `#4A7FF2` | links, focus ring, code keywords; the darkest blue to use for text |
| `accent-soft` | `#A9C1F5` | inline code, strings |
| `warning` | `#E8B768` | only for warnings on the website and in `oxy create`. The website also has its own colors for code |

`PLAN.md` lists the work in order; do the current task before later ones, move its **Now** line when a task is done, and keep it a plain numbered list. Use the terms in `GLOSSARY.md`. Commit messages follow `CONTRIBUTING.md`. Everything in the repository is in English, and docs follow the writing advice of the [humanizer](https://github.com/blader/humanizer) skill.

**Status (2026-12-25):** Windows and Linux. On Linux, a native app does not build with Blood 0.0.23, because of [blood#229](https://github.com/anomalyco/blood/issues/229). Update this file when the layout or a decision below changes.

- **One app, two front ends:** an app is a state struct, a message enum and `update(mut state, move msg)`. `oxy.native.run(window, state, update, view, sheet)` and `oxy.webview.run(window, state, update, page)` take the same first three arguments. Keep them equal: a new option goes in `oxy.Window` or in both functions.
- **The `oxy` command** writes what it links into `linked.blood`, which Git ignores: `STYLE` for a native app, `PAGE` for a webview app. `oxy.json` has what people see of the app (`title`, `publisher`, `description`). An app is a webview app when it has a `page` there, the page's folder; the web tool's commands are there too, and `types`, the file for the TypeScript types of `State` and `Msg`. The types come from `blood show --json`, and must match what `std.Json` writes. A webview app has its Blood code in `src-oxy/` and its page in `src-webview/`. The command goes into `src-oxy/` first (`enter_side`), so all paths start there, and it runs the web tool in `src-webview/`. A native app has no page, so its code is in the app's folder itself. An app with `package.blood` in its own folder still works, also with a page. When you change the Blood version, also change it in `pkg/oxy/cli/native_app.blood`, `webview_app.blood` and `doctor.blood`.
- **`oxy create`** and `oxy new` are one command. `wizard.blood` has the questions and `screen.blood` draws them with Blood's `pkg/tui`, so tests need no terminal. Vite's own maker writes the page, in the version `CREATE_VITE`, and then `Web.start` replaces its demo with Oxy's starter. In a starter, `⟦` and `⟧` are around what only TypeScript has. After a change to a starter or to `CREATE_VITE`, make an app with every template, and run `oxy test` and its `build`. Qwik's template needs `legacy-peer-deps` with npm.
- **`oxy init`** (`init.blood`) reads `package.json` and adds only `src-oxy/`, with its own `.gitignore` and `AGENTS.md`, so that it never changes a file of the project. `tools` has the web tools that it knows. In such an app there is no `src-webview/`, and `web_folder` takes the folder around `src-oxy/`.
- **The folders of an app** are on the page `structure` of the website, in the files that `template.blood` makes, and in `AGENTS_FOLDERS` for AI agents. Keep these three equal, and `examples/react` and the chat too. `oxy` itself knows only `src-oxy/` and `src-webview/`, and finds style files and tests in every folder.
- **`oxy doctor`** (`doctor.blood`) looks for Clang and the linker in the same places as Blood. When Oxy needs something new on the developer's computer, add it there and to the page `install`. `BLOOD` has the version of Blood.
- **A newer Oxy:** `newest.blood` asks GitHub for the tags with `git ls-remote`, at most three seconds. `oxy create` shows the answer in its window, and `oxy --version` only in a terminal, because a script reads its first line. Without Git or a network, nobody hears about it.
- **`oxy build`** makes everything without other tools, so that a new app can be packed at once. On Windows, `win/program.c` hides the console and adds the icon and the version, because Blood has no way to add those two. Its flag `-Wl,/SUBSYSTEM:WINDOWS` would hide the console, but also what an app prints under `oxy dev` and in its tests. `msi.blood` says what is in the `.msi`, as a list of steps, and `win/msi.c` does them with Windows' own `msi.dll`. The text in an `.msi` is UTF-8, except its summary, where Windows allows only a code page. `deb.blood`, `tar.blood` and `zip.blood` write their files byte by byte.
- **The installer's window** is an Oxy app with `oxy.installer`. `setup.blood` builds it, and `win/files.c` puts the `.msi` and the app's other files into its program. When somebody starts that program, `unpack.c` writes them to a folder in `%TEMP%`, starts itself again from there, and deletes the folder at the end. `oxy installer` writes the same app into `installer/`, where a developer changes it. Without a packed `.msi`, as under `oxy dev`, it only acts.
- **Links:** `oxy.json` names them in `links`. The `.msi` writes that name into the registry, and the `.deb` into the `.desktop` file. Windows starts the app again for each link, so `win/link.c` sends the link to the open app's hidden window, `OxyMailbox`. On Linux, GTK does this. Only a text that starts with the app's own name becomes a message.
- **Files:** `oxy.on_file` in `file.blood` does for files what `on_link` does for links. On Windows, `win/file.c` takes what somebody drops on a native window. In a page, the browser keeps the drop to itself, so `FILES` in `script.blood` gives it back, and `webview/win/drop.c` asks WebView2 for the paths. On Linux, `webview/linux/drop.c` gets the files before the page. A page may not send the message of a file, because then it could name any file (`names_a_file` in `call.blood`). The `.msi` only adds the app to the programs for a kind of file (`OpenWithProgids`), and the `.deb` tells Linux about new kinds (`file_kinds.blood`).
- **Updates:** `release.blood` has what is signed: the app's name, the system, the version, the file and its hash. `oxy build` signs it, and `oxy.update` checks it, so neither the server nor the page has to be trusted. A page can send the events of a download too, so C keeps the path of an installer only after its hash was right. On Windows, the app starts the new `setup.exe` with `OXY_UPDATE=<process>`, and `oxy.installer` waits for that process, installs and opens the app. On Linux, `pkexec dpkg -i` runs while the old app is open. The developer's key is in the folder for settings, never in the app.
- **Light and dark:** `oxy_window_colors` in C (`win/color.c`, `linux/color.c`) says 1 for light and 2 for dark: what the app asked for, or else the system. Linux answers 0 when nobody knows, because only the desktop's portal says it, and GLib is not in every native app. A native app is then dark. The webview gives the same to WebView2's profile and to GTK, which make `prefers-color-scheme` from it. A native test with `.System` is always dark, so that it does not depend on the computer.
- **Colors with a name:** `look/color_theme.blood` has every color of the theme twice, and `finished` puts the right ones into the rules before a window draws. Write `var(--name)` in the theme and in examples, never a color. A new color also needs its name in `COLORS` in `style/variable.blood`, because the `oxy` command checks the names without `oxy.native`. Text on something that changes only while the mouse presses it, or the keyboard is on it, keeps its color in the elements inside: `--selection` is therefore a color that `--text` can be read on.
- **Fonts** of a native app are files that a style file names in `@font-face`. `Look.face` has the number that `pkg/ui` knows a font by: 16 is the first `@font-face`. `link.blood` gives the sheet the app's folder under `oxy dev`, and nothing in `oxy build`, so that a built app reads only the files next to it. An `img` finds its file in the same folder (`Sheet.folder`), and `oxy build` copies `assets` for it.
- **Pictures** of a native app are read in C (`picture.c`), by Windows' own WIC and by GdkPixbuf, which opens while the app runs, so the `.deb` asks for it. `ui` has no name for a picture, so its `alt` is a text that nobody sees behind it. `draw` only notes which files it wants, because it cannot read any. `run` then loads them, draws again, and gives back those that the window no longer shows.
- **An installed app** is in `%LOCALAPPDATA%\Programs\<name>` or `/usr/lib/<name>`. `UpgradeCode` comes from the package's name, so a new name is another app. Keep `id` in `oxy.Window` equal to that name: the desktop on Linux finds the icon with it, and the uninstaller on Windows the key of the notifications.
- **Front ends are separate packages**, so that a native app never links WebView2.
- **Several windows:** `oxy.open_window` and `oxy.close_window` wait in `message.c`, like messages, and both `run` functions do them after each turn. There is one state, and one `view` or page for all windows, which looks at the window's `id`. The first window is the app's own: `websites`, `one_window` and the data folder come from it, and the others close with it. In C, `App` has what all windows share, and `Window` what each one has. WebView2 can call back after a window has closed, so a `Window` is never freed.
- **`oxy_window_newest`** finds the window that `pkg/ui` has just made, because `pkg/ui` does not give us its handle. It works only while one new window at a time has no place yet, so `show_window` opens them one by one.
- **Desktop features** are in `oxy.desktop`, a package of its own, so that only apps that use it link it. An app's `update` calls them directly: it says `needs { oxy.desktop.DesktopSys }`, and the app's `main` provides that service. A dialog blocks `update` until the person answers, while C keeps the window alive.
- **Messages from outside the window** (`oxy.send`, and the shortcuts and menus of `oxy.desktop`) wait in `pkg/oxy/message.c` as JSON, and both `run` functions take them one at a time, after the window's own work. That is why every `Msg` needs `std.Json`. The webview then sends the page the new state. Use this for anything else that comes from the system. C code sends one with `oxy_window_add_message`. Any thread may add one: `message.c` has a lock, and `oxy_window_wake` wakes the loop of the window. Every other function of `WindowSys` belongs to the window's thread, although the service is `shareable`.
- **`oxy.desktop` must build without a front end**, because a test of `update` has no window. So its C code knows `oxy_window_add_message` only as a weak symbol, in `message.c`. Windows allows that in only one file.
- **Native apps on Linux and GLib:** `oxy_native_share_turn` gives GLib a turn ten times a second, because the clipboard and shortcuts run on its loop, and `pkg/ui` has another one. In an app without `oxy.desktop` there is no GLib, and the turn only looks for messages from other threads.
- **Secrets:** Windows encrypts them (DPAPI), and the result is `secret-<name>.bin` in the app's data folder. Its Credential Manager takes only 2560 bytes, which is too short for some tokens. On Linux they are in the desktop's keyring, through `libsecret`, which `linux/secret.c` opens while the app runs, so that apps need no other package to build. Without a keyring it fails. Never save a secret unencrypted instead.
- **Opening things:** `open_link` takes only `https:`, `http:` and `mailto:`, and `open_path` refuses programs and scripts on Windows, because a path or link can come from a page. Keep both checks.
- **Menus:** `menu.blood` sends the lines one by one to `menu.c`, and then says where the menu goes. A menu belongs to the app's own window: the first `set_menu` finds it, and later calls keep it. In a page on Linux it goes into the box that `linux/window.c` puts around the web view.
- **The tray icon:** on Windows it has a hidden window of its own, `OxyTray`, so `oxy_desktop_window` must skip hidden ones. On Linux it is `StatusNotifierItem` with `com.canonical.dbusmenu`, written on GLib's D-Bus, because GTK 4 has no tray and the usual libraries need GTK 3. The icon is the app's own, which `oxy build` puts into the program, or its `.deb` into the system.
- **The taskbar:** Windows forgets progress and the number when the app's button is a new one, so `win/taskbar.c` waits for `TaskbarButtonCreated` and says both again. On Linux, a dock finds the app by the name of its `.desktop` file, and nobody can ask it whether it shows anything. So these two functions never fail.
- **`close_to_tray`** hides the app's own window instead of closing it, but only while there is a tray icon, so that nobody loses the app. When the icon goes, a hidden window comes back. The front ends do not know `oxy.desktop`, so the icon leaves a mark that they look for: the window property `oxy-tray-icon` on Windows, and data on the `GdkDisplay` on Linux. `pkg/ui` gives no way to do this in a native app on Linux.
- **Zoom** is the browser's own in a page, and `set_ui_scale` of `ui` in a native window. What C knows in points of the screen, such as the place of a right click, has to be divided by `ui_scale`.
- **The window fills the screen:** `maximize.c` keeps the last change for `on_maximize`, and only of the app's own window.
- **Another website in the window** (`oxy.webview.View`) is a second web view over the page, in `view.c` of each system. It has no `oxy`, no message handler and no relay, so nothing in it can call the app. `websites` decides where it may go, with the same rules as the page. A page cannot open one: Blood does, in the window whose page called (`oxy_webview_caller`). Only a window's own page may go to the app's own site (`may_go` in `win/rules.c`, `is_page` in `linux/rules.c`), and nothing in a page or a view may open a window, because it would have no rules.
- **`own_scripts_only`** is part of the one policy that `rules.blood` makes. WebKit ignores every other policy, in a header or a `meta`, as soon as the view has a default one. So a new rule must go into that policy too.
- **A long list** (`draw/list.blood`): rows with `content-visibility: auto` and a `height` are drawn only near what the window shows, in a list of more than `MANY` elements. `run` looks after each turn at how far the list is, and draws again when the window needs other rows. The row with the keyboard stays, and so does a child without a height, such as a heading, whose real height comes from the drawing before (`Memory.others`). A test of an app gets all rows, so only `list_tests.blood` and `tests/rows` check this.
- **An app's own title bar:** `title_bar: false` in `oxy.Window`. Windows keeps its frame, so shadow, snapping and resizing still work, and only the top part goes. In a page, `data-oxy-drag` marks what moves the window: WebView2 reads it as `app-region`, and on Linux the relay sends the press to GTK. In a native app, `app-region: drag` does it: after each layout, `run` tells `native/win/frame.c` where those elements are. The buttons call `oxy.desktop.minimize`, `toggle_maximize` and `close`.
- **End-to-end tests** (`check` and `check_serve`) run inside a plain Blood `test`, so a released app has nothing in it that could press its buttons. The webview's `check` adds a script to the page that asks for steps with `oxy.call("oxy.step")`; only `check` answers that name. A page says when it is about to press or type, so that a page which loads again gets a step that the page before it has not done. The native `check` finds a control in `Notes`, where the drawing writes every control and text down during a test, asks `ui` where it is, and puts real mouse and key events in the window's queue. It puts its mouse back ten times a second, because Windows also sends the place of the real one. Windows without a real screen can have 640 x 480, as on Avrea, and `ui` makes no window larger than the screen, so what a test clicks must fit there.
- **What a native window remembers by itself** is in `Memory` (`memory.blood`): which menu is open, which `details` are open, and where things were. So controls send an `Event<Msg>`, and only `Event.App` and `Event.Pick` have a message for the app.
- **A `form`** has one message, and `Spot.form` says which form a control is in. Enter in a text field sends it, and so does a button without a message, unless its `type` is `button`. When all buttons that send it are disabled, Enter does nothing (`enter` in `draw.blood`), and `check` in a page does what a browser does.
- **A `log`** (`role: "log"`) stays at its end. `Memory.follow` in `log.blood` compares where the end was with where it is now, after each layout, because `ui` tells nobody that something has scrolled.
- **The Tab key** goes through the elements in the order of the tree. `ui` would use the order of the drawing, which is another one from right to left. So `Notes.stops` keeps our order, and `tabs` in `native.blood` leaves out what `ui` itself would skip.
- **From right to left:** `dir` sets `Look.rtl`, and children inherit it. `ui` knows only left to right, so `draw` gives it the children of a row in reverse order, and `look/direction.blood` swaps the sides in Oxy's theme, but never in the app's own style files. Charts and code stay as they are. A new control with a left and a right side has to look at `Look.rtl`. The letters are Blood's work ([blood#2076](https://github.com/anomalyco/blood/issues/2076), [blood#2487](https://github.com/anomalyco/blood/issues/2487)).
- **Text of several lines** ignores `text_align` in `ui` ([blood#2267](https://github.com/anomalyco/blood/issues/2267)), so `draw/text.blood` breaks the lines itself, one drawing later. Delete that part when Blood is fixed.
- **Charts** are a `Canvas` with elements over it, one for each label, so that a label has a tooltip. A canvas takes 256 strokes and 128 triangles. In `ui`, `paint_rect` and `paint_text` work only before the first child of a container, and nothing says so when they are too late.
- **Things in front of a native window** (menus, popovers, dialogs, tooltips) are a list of `Front`, which `show` draws after the window. `ui` cannot place something next to a control, so `run` keeps the control's place after each turn in `Memory.places`, and the next drawing uses it. The first drawing of a menu is therefore invisible.
- **Components** (`native/component/`) are functions of `Build` that only put elements together. Their look is in `look/component_theme.blood`, under a class that starts with `oxy-`, and never in Blood code, so that an app can change all of it. `.className()` adds to that class. An element with `onChange` gets the `value` of the button, radio button or option in it that somebody clicks (`Spot.group`).
- **Props on a component** go to the element that people mean: `Element.box()` is the one with the look, such as the panel of a menu, and `Element.control()` the one that people use, such as the input in an `.oxy-choice`. A new component made of several elements needs a rule there. `disabled` goes down to everything in an element, as in a `fieldset`.
- **The right mouse button:** `pkg/ui` gives it to us only on macOS. On Windows, `native/win/frame.c` takes it from the window and `run` opens the `context_menu` there. On Linux, `native/linux/mouse.c` listens to X11 or Wayland next to `ui`.
- **Tooltips** are ours, not `ui`'s, because `ui` has them only on controls. `Notes.tips` has the elements with a `title`, and `under_mouse` in `native.blood` finds the one with the mouse on it.
- **`ui` draws some views twice**, first to measure them (`is_probe`). Only a real drawing may write to `Notes`, or a test and the menus look at the wrong places.
- **A `dialog` with a `side`** is a drawer. `draw/dialog.blood` slides it in with a spring of `ui`. It leaves with a fade, because `ui` moves nothing that the app has already removed. `ui` gives the keyboard to nothing that nobody sees, so `Shown.ready` waits until the dialog is there. A test skips this movement, so only `tests/linux/native.py` checks it.
- **`oxy.send_after`** waits in `message.c` as a `Change`. A native app gives it to `ui`'s own timer, and a webview app to `later.c`.
- **A hover card** is a `popover` with the role `hover-card`. `ui` has no timer for a pointer that rests, so `run` counts the time (`REST`) and sends `Event.Rest`.
- **No text field with several lines:** `ui` draws one, but its window loop sends the keyboard only to fields with one line. Task 34 waits for [blood#2249](https://github.com/anomalyco/blood/issues/2249), so look at it with every new Blood version.
- **Attack tests:** `attack_tests.blood` in `cli/` uses [crip](https://github.com/drj613/crip), by drj613. It answers every call to the disk in every wrong way, one at a time. Code that writes files needs such a test, and all of them have to pass before every release. `crip` is in `test_deps`, so nobody who uses Oxy downloads it. It has no licence file, so never copy its code.
- **`oxy dev`** (`cli/dev.blood`) looks at the app's files three times a second, and talks to the open app through its standard input: one `Edit` as JSON in each line (`edit.blood`, `edit.c`). `Style` and `Reload` leave the app open, and `End` closes it, after the new program is built. The app reads its input only with `OXY_DEV=live`, which only `oxy dev` sets. When `oxy dev` ends, the input ends, and then so does the app. Windows cannot replace a program that runs, so two of them take turns, in `.oxy/dev/`.
- **`.oxy/`** in an app's folder has what `oxy` itself writes, and its own `.gitignore`. Do not write into `.blood`: when that folder exists, Blood 0.0.23 prints a warning with every command.
- **Tests have their own data:** `oxy test` sets `OXY_TEST` to a folder in `.oxy/`. `oxy.desktop` then keeps its data there, on Linux keeps secrets only in memory, and answers a file dialog with `.None`, because nobody is there to choose. Code that writes to the person's computer has to look at `OXY_TEST` too.
- **Blood runs tests side by side**, each in its own process, and ends every program that a test started. So on Windows each webview test gets its own data folder, `%TEMP%\oxy-test-<process>`. With a shared folder the tests would share one browser and lose it.
- **What every window does without setup** is in `pkg/oxy/window.blood`: one window per app, and the place from last time, in `window.ini` in the app's data folder, or `window-settings.ini` for the window `settings`. A place counts only while the app asks for the same size. A test does neither. `oxy dev` and `oxy test` set `OXY_DEV=1`, and then every start opens a window, because the open one can be an older version. On Linux this is in the webview's `again.c` and `place.c`, because it needs GTK, and native apps there have neither.
- **Developer tools** are off when the page is `app:FOLDER`, which only `oxy build` writes.
- **`agents.blood`** in `pkg/oxy/cli` is the `AGENTS.md` of every new app. After a change to it or to the API, let an agent that knows only a new app build something in it, and correct what it got wrong.
- **`transparent: true`** needs a webview, or a native app on Windows. `pkg/ui` gives no way to change its window on Linux, so a native app there also keeps the system's title bar.
- **Windows notifications** need an app that Windows knows by name, so `notify` writes the window's title under `HKCU\Software\Classes\AppUserModelId\<id>`. The `.msi` removes that key.
- **Bridge:** with `run`, the page uses `oxy.onState(fn)` and `oxy.send(msg)`, and can only send messages that the app's enum has. With `serve`, it uses `await oxy.call(name, args)`, and the names in the closure's `match` are the only functions it can reach. Blood pulls calls from a queue in C (`oxy_webview_next`), so apps have no callbacks to approve. Keep it that way.
- **Bridge security:** a call is accepted, and a reply sent, only when the top page has the same scheme, host and port as the app's own page (on Windows `is_own_site`, on Linux the relay in `linux/bridge.c`). Other websites and foreign frames get nothing. A page on another computer must use `https`. `tests/windows.ps1` and `tests/linux.py` attack every way in; run them after any change to `pkg/oxy/webview/`.
- **Safety rules:** a page may do only what the app's Blood code lists. Functions are the names in the `match`, or the enum. Websites are `websites` in `oxy.Window`. Folders are `oxy.files`. Nothing the page can write, such as a file or a `meta` element, may ever add to them.
- **Plugins:** a plugin is a normal Blood package that does not depend on Oxy, so it works in both front ends and cannot ask for another version of Oxy. It cannot offer its functions to a page itself: the app names each one in its `match`, or calls it from `update`. What the plugin's own code may use is the `caps` on its `Dep`, which Blood checks. Do not add a way to allow all functions of a plugin at once.
- **How websites are refused:** `rules.blood` checks the list and makes a Content Security Policy. On Linux, WebKit takes it as the view's default, and `page.c` sends it with every file, because the default does not reach workers. On Windows, a script in `rules.c` sets it before the page's own code runs. A policy does not cover where the window goes, so `rules.c` on both systems refuses that. On Windows this takes two events, because WebView2 sends the request before it can be cancelled.
- **On Windows, an app without `websites` gets a browser without a network** (`--host-rules`). That also stops what a policy cannot: prefetching and workers. `network.c` passes it in WebView2's options, because WebView2 ignores the variables `WEBVIEW2_*` in an app that runs as administrator. An app with websites does not get it, because the switch would hide a company's proxy too. The two known gaps are in `$known` in `tests/windows/leaks.ps1`.
- **One data folder, one browser:** on Windows, all windows of an app share a browser, and it must have been started with the same switches. WebView2 answers `ERROR_BUSY` or `ERROR_INVALID_STATE` when it was not, or while an old one closes, and `browser.c` then tries again for two minutes.
- **WebKitGTK does not say which site sent a message**, and it lets every frame send one. So on Linux only our relay can send. It runs in its own script world, which pages cannot reach, and it stops on any other site. Never register the message handler in the page's world.
- **WebKitGTK's sandbox** needs `bwrap`, which stock Ubuntu 24.04 blocks for most programs, and then the app would crash. `check_sandbox` tests this, as WebKitGTK itself does inside containers, and lets the page run without the sandbox when it must. Machines that allow the sandbox test this too, by switching it off for a moment.
- **No compiled files in the repository.** `win/runtime.c` does what Microsoft's `WebView2LoaderStatic.lib` did: it reads in the registry where the WebView2 runtime is, and calls the same function in it, which Microsoft does not document.
- `pkg/oxy/webview/win/webview2/`: the header of Microsoft's WebView2 SDK and its licence, unchanged. They stay in the repository because Blood has no build hooks, so app developers would otherwise need a setup step. Its `README.md` has the version and the update steps.
- `tests/windows.ps1`: drives the example apps through UI Automation.
- `tests/linux.py`: the same for Linux, on a virtual screen. It reads the windows from pictures, because `pkg/ui` has no accessibility on Linux yet. `tests/linux/own_ui.sh` works around blood#229 for CI: it copies the downloaded `ui` and `tui` into the workspace, where Blood accepts them. It changes the manifests, so do not run it in a folder with work in it. Delete it when Blood is fixed.
- **CI:** `.github/workflows/ci.yml` runs on our own computer for each push to a branch, with only the topics that `tests/affected.py` picks for the files that changed. When you add a topic, or a package starts to use another, change the rules there. A branch whose name starts with `release` runs every topic, and so must the last push before each tag. `tests/windows/lanes.ps1` and `tests/linux/lanes.sh` run the topics side by side, and keep what Blood has built. Everything reaches `main` through a pull request whose last commit has passed, never through a direct push.
- **Pull requests from forks** run on [Avrea](https://docs.avrea.com/avrea-ci/) with `.avrea/workflows/ci.yml`, because code of a stranger must never run on our own computer. So `.github/workflows/ci.yml` must never get `pull_request` or `pull_request_target`. To try something on a clean machine, push it to a branch whose name ends in `-trial`; `windows-trial` runs only Windows. The logs of both are public, so print no names, addresses or paths of the computer.
- `site/`: the docs website, made with React, React Compiler and React Router. `npm run build` writes every page as a file into `site/out/client`, so no server runs our code. That folder is the branch `gh-pages`, which GitHub Pages shows at `oxy.bloodpkgs.org`. Publish it by hand after a merge: `bash site/publish.sh`. It is not a Blood package, and nothing in `pkg/` may need Node.js because of it.
- **Nothing on the website moves when the page changes:** the window's bar, the menu and the names on the right stay in place at every height. So one route shows every page and language, and the browser never loads the website again. The groups of the menu fold, and what the reader has opened stays open on the next page. The current page in the menu is not bold, the icons are inside each page, and a script in the head sets the reader's system before the browser draws. A font may not be inside the style (`assetsInlineLimit: 0`), because then it comes too late.
- **The search of the website** has no server. `search-index.ts` writes one file of texts for each language while the website is made, the browser loads it when somebody opens the search, and `find.ts` looks for parts of words, because Thai, Japanese and Chinese have no spaces between them.
- **Addresses of the website** have no `.html`, as in `/th/first-app`. `tidy.ts` renames the files for that, and the script in the head corrects the old addresses, which are in our older releases.
- **The pages of the website** are the docs for people who use Oxy, so change them together with the API. The English page is the original. A translation has the same headings in the same order, and `[code]` in place of each code block, so code exists only once. `npm test` in `site` compares them. After a change to an English page, change the other languages too.
- **Pages of components:** each component of the native front end has a page in `site/content/en/components/`, and its name in `MENU` and in `components.md`. `site/pictures/` draws the pictures. `make.ts` turns the examples and style files of these pages into the app `pictures`, so `blood check` finds one that is wrong. A picture right above a code block comes from that code. After a change to an example, or to how a component looks, run `node pictures/make.ts --draw` in `site`, on Windows, look at the pictures and commit them. Names after `--draw` draw only those. No window opens, because `pkg/ui` draws into a file with `--headless-render`. A new example can need a message or a value in `site/pictures/main.blood`.
- `examples/counter`: one app in both front ends. `app/` is shared, and `native/` and `webview/` are separate packages because Blood allows one entry point per package.
- `examples/components`: every component of the native front end, one file for each page.
- `examples/desktop`: every desktop feature, in one app with both front ends, laid out like `examples/counter`.
- `examples/windows`: an app with a second window for its settings, laid out like `examples/counter`.
- `examples/titlebar`: an app with its own title bar in a transparent window, laid out like `examples/counter`.
- `examples/react`: a webview app made with Vite, React and TypeScript. It is an app like the ones of our users, with Oxy from Git, so it is not in the workspace. `tests/linux/react.py` and `tests/windows/react.ps1` run it with this working copy. After a change to its `State` or `Msg`, run `oxy test` there and commit the new `src-webview/src/oxy.d.ts`.
- `examples/webview`: a local HTML page that calls Blood functions through `serve`.
- [oxy-example-appchat](https://github.com/mysbryce/oxy-example-appchat): the chat on the page `showcase` of the website, in a repository of its own, as an app of our users. It has a server too. After a change to `form`, `log` or `oxy.send`, run its tests with the new Oxy.
- `examples/plugin`: an app that uses a plugin from [oxy-plugin-example](https://github.com/mysbryce/oxy-plugin-example), pinned to a commit.
- `examples/native`: a small native app with its own style.

## Code layout

```
pkg/oxy/             package `oxy`: what both front ends share (`Window`, `Error`, `Step`)
  window.blood       what every window does without setup, with its C code in `win/window.c`, and `win/limit.c` for the smallest size, a fixed size and a place in front. `linux/window.c` only keeps these sizes for the webview. `win/thread.c` wakes the window for a message from another thread, and takes links
  message.blood      `send`, `open_window` and `close_window`, and what waits in `message.c`
  zoom.blood         `set_zoom`, how large everything in the windows is
  maximize.c         when the app's own window starts or stops to fill the screen, for `on_maximize`
  color.blood        light or dark: `color_scheme` and `set_color_scheme`, with `win/color.c` (also the title bars) and `linux/color.c`
  edit.blood         what `oxy dev` tells the open app, with `edit.c`
  link.blood         links that open the app, with `link.c`, `win/link.c` and `linux/link.c`
  file.blood         files that open the app or that somebody drops on it, with `file.c`, `win/file.c` and `linux/file.c`
  release.blood      one signed version of an app: what the `oxy` command writes and `oxy.update` reads
  style/             package `oxy.style`: reads style files and says what is wrong in them, no C code. `variable.blood` has the colors with a name
  native/            package `oxy.native`
    native.blood     the API: `run`
    check.blood      `check`, for end-to-end tests
    memory.blood     what a window remembers by itself, and what its controls send
    log.blood        keeps a list with `role: "log"` at its end
    element/         the tree: tags, props, and the functions that make elements
    component/       components made of elements, one file for each kind, such as `chart.blood` and `navigation.blood`
    look/            Oxy's theme (`theme.blood` for elements, `component_theme.blood` for components, `color_theme.blood` for the colors of both), which rule wins for an element, and `direction.blood`, which swaps left and right
    draw/            turns the tree into `pkg/ui` calls, with one file for each kind of control. `front.blood` has what is in front of the window, and `text.blood` the lines of a text
    win/, linux/     in C: `frame.c`, the window without the system's title bar, `font.c`, where the app's fonts are, and `picture.c`, which reads the file of an `img`. `linux/mouse.c` has the right mouse button
  webview/           package `oxy.webview`
    webview.blood    the API: `run` and `serve`
    check.blood      `check` and `check_serve`, for end-to-end tests
    call.blood       one call from the page, and its answer
    script.blood     the JavaScript that every page gets
    view.blood       `View`, another website in a part of the window
    queue.c          the calls that wait for Blood, for every system
    win/             Windows, in C: `open.c` (what Blood calls), `window.c` (one window), `frame.c` (title bar and transparency), `runtime.c` (finds the WebView2 runtime), `browser.c` (starts WebView2 in a window), `page.c` (what to show), `bridge.c` (who may call), `later.c` (`oxy.send_after`), `rules.c` (where the page may go), `drop.c` (dropped files), `view.c` (another website in the window), `network.c` (no network without `websites`)
    linux/           Linux, in C: `open.c` (what Blood calls), `window.c` (one window), `frame.c`, `again.c` (the app is open already), `place.c` (the size from last time), `page.c` (what to show, and the files of a folder), `bridge.c` (who may call), `later.c`, `color.c` (light or dark), `rules.c` (where the page may go), `drop.c` (dropped files), `view.c` (another website in the window)
    rules.blood      checks the app's `websites`, and makes the page's policy from them
  desktop/           package `oxy.desktop`: what an app can ask of the system, for both front ends
    desktop.blood    the API, except for the next six
    dialog.blood, settings.blood, secret.blood, shortcut.blood
    menu.blood       the menu bar, menus at the mouse and the tray icon
    taskbar.blood    progress and a number in the taskbar
    link.blood       which links may open
    data.c, shortcut.c, menu.c, message.c   settings and log, the list of shortcuts, the lines of a menu, and messages for `update`, for every system
    answer.c         the path that a dialog gave, until Blood takes it, for every system
    win/, linux/     one C file for each feature
  update/            package `oxy.update`: an app that replaces itself. In C, for each system: `load.c` (loads and checks) and `start.c` (starts the new version)
  installer/         package `oxy.installer`: what the window of an installer does. In C: `unpack.c`, `install.c` and `app.c` (what the `.msi` says about the app), and `linux/preview.c`, which only acts
  files/             package `oxy.files`: keeps file names from a page inside a folder, no C code
  cli/               package `oxy.cli`, the `oxy` command: `new.blood`, `init.blood`, `dev.blood`, `run.blood` (`test`), `doctor.blood`, `build.blood`, one file for each kind of package (`msi`, `setup`, `deb`, `tar`, `zip`), `update.blood` (`oxy key`, and signing), `pack.blood` (what they share), `link.blood`, `types.blood` (the TypeScript types of the app, with `typing.blood`, which turns one Blood type into TypeScript), `template.blood` (the files of a new app, with `native_app.blood`, `webview_app.blood` and `agents.blood`), and `create/`: the questions of `oxy create`, Vite's templates and a starter for each framework
examples/            one folder for each example app
site/                the docs website, with Vite and TypeScript
  content/           one folder for each language: its pages, and `words.json` for everything else
  src/               `page.tsx` is the only route, with `home.tsx` and `docs.tsx`. `lost.tsx` is what people see at an address that does not exist, or when a page did not load. `content.server.ts` reads the pages while the website is made, with `markdown.ts`, the part of Markdown that they use, and `code.ts`, which colors code. `search.tsx` is the search. `languages.ts` has the languages, the menu and the addresses. An icon in `icons.svg` has the name of its page
  pictures/          the app that draws the pictures of the component pages. `make.ts` writes its `examples.blood`, and `crop.ts` cuts the pictures
  browser.test.ts    uses the finished website in a browser: `npm run build`, `npx playwright install chromium` once, then `npm run test:browser`
tests/attacked/      the app that the `bridge` and `leaks` tests attack. It takes its page and websites as arguments
brand/               draws the logo and the banner: `blood run brand.main`. It also writes the icon of new apps into `pkg/oxy/cli/icon.blood`
tests/threads/       a native app that gets messages from a thread while nobody touches it
tests/rows/          a native app with a list of 3000 rows
tests/options/       a page for `own_scripts_only` and `zoom`
tests/view/          a page that shows another website, and that website
tests/updates/       the app that updates itself in the tests, for both systems
tests/leaks/         a page that tries every way to reach another website, for both systems
tests/windows.ps1    window tests; `tests/windows/` has the helpers (`driver.ps1`, `command.ps1` for topics that use the `oxy` command, and `apps.ps1` for the new apps that `cli` and `pack` share) and `lanes.ps1`, which runs topics side by side, and one file for each topic (`counter`, `window`, `several`, `native`, `webview`, `bridge`, `leaks`, `desktop`, `files`, `system`, `menu`, `titlebar`, `dev`, `cli`, `create`, `updates`, `react`). `pack` is a part of `cli` that runs by itself only on Windows, where it takes long
tests/linux.py       the same for Linux, with its files in `tests/linux/`, such as `lanes.sh` and the `Dockerfile` for it
```

Keep it this way:

- One topic per file, named after the topic. Split a file when it has a second topic or passes about 150 lines. Do not make files such as `utils` or `helpers`.
- A package's folder matches its namespace: `oxy.native` is in `pkg/oxy/native`. Folders inside a package keep its namespace and need no `package.blood`.
- The file named after the package has only its public API. Everything else goes in a topic file.
- Tests are next to the code: `color.blood` and `color_tests.blood`. `page_tests.blood` has the page that several native tests share.
- Code for one system goes in a folder: `win/`, `mac/` or `linux/`. A C name that several files use starts with `oxy_webview_`, because all C code in an app shares one list of names.

## Commands

`check`, `lint`, `test`, `run` and `build` were run with Blood v0.0.23 on Windows. The other flags come from Blood's docs and CLI source. Run them inside a `package.blood` or `workspace.blood` tree; elsewhere `check`, `test` and `build` exit 2.

```sh
blood pkg fetch                      # once in a fresh clone, and after package.lock changes
blood check                          # typecheck and ownership
blood lint pkg examples              # without a path it also lints downloaded packages; --fix applies fixes
blood test                           # all tests; some open windows for a moment
blood test path/to/foo_tests.blood   # one file
blood test -k "part of test name"    # one test, by name filter; no match exits 2
blood test --failed                  # rerun failures
powershell -ExecutionPolicy Bypass -File tests/windows.ps1   # opens every example window and uses it; add topics such as `native cli` to run only those
python3 tests/linux.py               # the same on Linux; also takes topics
blood run native.main                # run an entry point; this one opens the native example
blood run counter.native.main        # the shared example, native; `counter.webview.main` is the same app as a webview
blood run webview.main               # opens the webview example; run webview examples from the repository root
blood build oxy.cli.main -o oxy.exe  # the `oxy` command
blood build <pkg>.main -o app.exe    # add --release for an optimized build
npm --prefix site run dev            # the docs website, while you write; `npm install` in `site` first
npm --prefix site test               # what the pages say, in every language
```

`blood fmt` is not implemented.

## Versions

The rules are in `CONTRIBUTING.md`. Raise the version yourself, without asking, when a finished task changes something that people who use Oxy will notice:

1. Pick the new number from the largest change under "Unreleased" in `CHANGELOG.md`. Until 1.0.0, most tasks raise only PATCH, also when they add a feature.
2. Write it in `version` in every `package.blood` under `pkg/oxy`.
3. In `CHANGELOG.md`, move the "Unreleased" lines under a new heading with the number and the date.
4. Commit it with the task, or as `chore: bump version to X.Y.Z`.

Ask the user before 1.0.0, and before making a Git tag or a GitHub release. Apps get Oxy by its Git tag, so a pushed tag publishes that version for good.

## Find code

Search first, and open only the part of a file you need. This also applies after a context summary. Tell every agent you start to follow this section.

- `blood map --sig 'oxy.*'` lists everything in our packages with signatures, in about 25 lines. `blood map --sig examples` does the same for the examples. It is offline and always current.
- `blood show oxy.webview.serve` prints one definition with its docs. Add `--callers` to see what uses it.
- Blood's index does not cover C. Search `pkg/oxy/webview/**/*.c` as text, and leave out `win/webview2/`, which is Microsoft's.

## Blood reference

Blood is pre-alpha and breaks compatibility between releases. Do not write it from memory or by analogy with Rust. Look things up offline with the installed compiler:

- `blood guide <topic>`: `language`, `ownership`, `effects`, `ffi`, `ui`, `packages`, `testing`, `concurrency`, `style`, `traps`
- `blood map --sig 'ui.*'` lists signatures; `blood show SYM` prints a definition

Source: https://github.com/anomalyco/blood (branch `dev`).

Easy to get wrong:

- There are no imports. Only prelude items are bare; write full paths such as `std.json.Value`.
- Manifests are `package.blood` and `workspace.blood`, in Blood syntax, not TOML. The `toolchain: "X.Y.Z"` field pins the compiler.
- Functions declare effects with `needs { ... }` and errors with `fails { ... }`. Services are supplied with `provide { ... }`.
- Tests go in a sibling `foo_tests.blood`.
- Packages get no capabilities by default. Grant them through `caps` on the `Dep`.

## Platform constraints that shape the design

- **Visual Studio outside `Program Files`:** builds fail with "refused external package `ui`" because Blood trusts MSVC headers only in the default folder or where `VCToolsInstallDir` points. Use a Developer PowerShell for Visual Studio, or set that variable.
- **Built programs on Windows** open a console window, and `oxy build` corrects that. They would also need `VCRUNTIME140.dll`, which Windows does not include ([blood#1470](https://github.com/anomalyco/blood/issues/1470)), so `libvcruntime` in `pkg/oxy/package.blood` puts it into the program.
- **Windows support in Blood is experimental.** The target is `x86_64-pc-windows-msvc`. It needs Clang 16+, `lld-link`, the Visual Studio C++ Build Tools and a Windows SDK. Blood's own docs say `pkg/ui` desktop apps on Windows passed only on an earlier compiler, but `examples/native` works with v0.0.23.
- **Put WebView2's COM code in C.** Calling a COM vtable from Blood requires `std.Unsafe`, which only `std`, the compiler and local packages declaring `ffi` may hold. Oxy is an external dependency in its users' apps, so it cannot rely on it. Instead, compile C files through `ffi: Ffi { windows: Link { c_sources: [...], libs: [...] } }`, expose flat C functions, and bind them with `extern service`. Blood's `pkg/ui/win/*.c` and `pkg/ui/package.blood` are the working example.
- **Callbacks from C into Blood** use `@c_fn("symbol")`.
- **`provide`** is allowed only in a package's own entry `main`, never inside a library, so every app writes `provide { oxy.webview.Host }` or `provide { oxy.native.Host }` itself.
- **A closure cannot change state it captured when that state has a generic type.** Own the loop instead, as `oxy.webview.run` does.
- **Blood cannot put a file inside a program yet:** `@include_bytes` answers `not_built_yet`. So `oxy build` puts a webview app's page in a folder next to the program, and the app finds it as `app:FOLDER`. Never look for a built app's page in the current folder: a page from there could call the app's functions.
- **Linux packages:** the webview needs `libwebkitgtk-6.0-dev`. Secrets need `libsecret-1-0` while the app runs. `oxy.desktop` needs GTK 4.10 or newer, which that package brings along; without it, install `libgtk-4-dev`. The native front end needs Clang 19 or newer, a Vulkan driver, `wgpu-native` v29 in `/usr/local`, and the development packages in `tests/linux/Dockerfile`. Fedora does not work yet: it keeps two header folders in `/usr/lib64`, which Blood does not allow in `c_flags`.
- **The `system` and `menu` tests** use the clipboard, the browser, the registry, the keyboard and the mouse, so on Windows they run only when `CI` is set.
- **The title bar tests put the window in front** of everything for a moment, because they read the screen and ask what the mouse would do there. They can fail while a full-screen program runs.
- **Do not run two builds of this workspace at once.** The newer one cancels the older ("source was superseded").
- **What Blood builds and downloads** is in one cache for all projects: `%LOCALAPPDATA%\blood\cache` or `~/.cache/blood`. `blood cache prune --max-gb 20` makes it smaller. When a folder `.blood` exists, every command warns about it.
- **Apps that use `oxy.native` from Git** also need `grants: [Grant { via: ["oxy.native", "ui.app"], allow_ffi: true }]` and a direct `Dep` on `ui`.
- **Apps that depend on Oxy** must set `allow_ffi: true` on the `Dep` and list Oxy's callbacks in `allow_callbacks`. Keep that callback list short and stable, because it is part of the public API.
- **Blood has no webview package.** It does have `pkg/ui`, a GPU-drawn native toolkit (Direct3D 12 on Windows, Metal on macOS, wgpu/Vulkan on Linux).
- **`pkg/ui` can place a native subview but does not create one.** `View.surface(key, slot_id, w, h)` reserves a layout slot, and `Scene.surface(slot_id)` returns its rect, clip and visibility. Creating the webview and moving it to that rect is Oxy's job. On Windows that needs the parent HWND, and the only accessor found (`ui_win_hwnd_for_host`) is documented as being for internal shell tests. Solve that first if a webview must sit inside a `pkg/ui` window; a webview-only window can use Oxy's own Win32 code.

## Native UI syntax

This section is for the native front end only.

Native views are a tree of elements, shaped like Flutter and GPUI, with HTML tag names, React's prop names and style files (`app.style`):

```blood
o.div(.{ className: "card" }, [
    o.h1("Count: ${s.count}"),
    o.p("Hello").color("hsl(219, 10%, 60%)"),
    o.button("Add").className("quiet").onClick(.Add).borderRadius(6.0),
])
```

```css
.card { padding: 20px; background: #0F1114 }
.card button.quiet:hover { background: slategray }
```

- Elements use HTML tag names. Props use React's names (`className`, `borderRadius`, `onClick`). This is a deliberate exception to Blood's snake_case style. Style files use the names CSS has (`border-radius`). Do not invent a name when React or CSS has one.
- Every prop works both in the `.{ ... }` block and as a chained call, and `.child(...)` works in place of the children list.
- Call this feature "style", never "CSS", in names, docs and messages: `.style` files, `oxy.style.sheet(...)`. It follows CSS syntax but supports only part of it. "CSS" means the real thing inside a webview.
- Colors are text: hex, `rgb()`, `hsl()`, `oklch()` or a name. Blood's `color` package reads all of them except `hsl()`. Sizes in Blood code are floats, in points.
- Colors with a name are the custom properties of CSS, but only colors, and only in `body` or `:root`: `body { --brand: #7A1FA2 }`, then `var(--brand)`. `@media` takes only `(prefers-color-scheme: light)` and `dark`.
- Style order, weakest first: Oxy's theme, the app's style files, the element's own props. The theme is written the same way as a style file.
- `oxy dev` and `oxy build` join the app's `.style` files and write them into `linked.blood` as `const STYLE`, which the app gives to `run`. An app without the command writes that constant itself with `oxy.style.sheet(r##"..."##)`, as `examples/native` does. Blood reads it at compile time, so nothing is parsed at startup, and a mistake in a style file stops the build.
- Blood reports such a mistake only as `assertion_failed`, without the line. `oxy.style.read` says where it is and why, and the `oxy` command prints that before it builds.
- Events send a message (`.onClick(.Add)`). Blood closures cannot be stored, but plain functions can, so a text field takes the message's name: `.onChange(Msg.Name)` for `Name(str)`.
- A checkbox is `o.input(.{ type: "checkbox", checked: s.save }).onClick(.Save)`, and a switch is the same with `role: "switch"`. `o.checkbox` and `o.toggle_switch` put it in an `o.label` with its words, so that they name it and a click on them works.
- `o.canvas(draw, .{ width, height }, [...])` is a drawing with elements in front of it. `draw` is a plain function that gets a `Canvas`, whose names are those of the web: `fillStyle` and `fillRect`.
- `font-family` takes the name of an `@font-face`, or `monospace`. Any other name is the system's font.
- Selectors can use tags, `.class`, `#id`, `[type=...]`, `[role=...]`, `[variant=...]`, `[size=...]`, `[side=...]`, `[orientation=...]`, `:hover`, `:active`, `:checked`, `:disabled`, `:first-child`, `:last-child`, spaces, `>` and commas. `body` is the window. Text color, font, size and weight pass down to children.
- `width` fills the space by default. Inside a row, an element is as wide as its content, unless it has `flex-grow`; a text field always fills. `100%` and `fit-content` are the only sizes that are not in points.
- `o` is a `Build<Msg>` value that carries the app's message type. Without it, chained calls need `<Msg>` written out.
- Store the tree as a flat list, parent first. Blood cannot build generic types that contain themselves ([blood#700](https://github.com/anomalyco/blood/issues/700)); they pass `blood check` and fail in `blood build`.

Set by `pkg/ui`, so Oxy cannot change it:

- The focus ring is the text color, not our `accent`. A focused control uses its `:active` colors.
- An empty text field shows its name when it has no `placeholder`.
- On Linux, symbols are plain characters, such as `?` for `magnifyingglass`.
