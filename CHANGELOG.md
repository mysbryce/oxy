# Changelog

Changes that matter to people who use Oxy, newest first. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow [Semantic Versioning](https://semver.org/). 0.7.9 is the first version that people can download.

## Unreleased

## 0.7.16 - 2026-12-28

### Added

- Native apps on Linux. They draw with Vulkan. The page [Install Oxy](https://oxy.bloodpkgs.org/install) has the packages that they need to build, and `oxy doctor` looks for them. They cannot have their own title bar or a transparent window yet.

### Changed

- Oxy needs Blood 0.0.25. Write `toolchain: "0.0.25"` in your `package.blood`, and run `blood pkg update`. A native app that uses `ui.motion` itself now finds it in Blood's package `motion`.
- On Windows, Oxy finds the WebView2 runtime with its own code, and no longer with a compiled file from Microsoft. That makes Oxy 11 MB smaller to download. The variables `WEBVIEW2_BROWSER_EXECUTABLE_FOLDER` and `WEBVIEW2_USER_DATA_FOLDER`, which that file read, do nothing in an Oxy app now. `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS` still works.

### Fixed

- On Linux, the Tab key goes back to the page after the last link of an `oxy.webview.View`. Before, the keyboard was in neither of them.
- An `oxy.webview.View` that goes to another address while it still loads scrolls to the asked place in the new website, and not in the one that is going away.
- In a test of a native app, the real mouse and other windows no longer close a hover card or a tooltip that a step waits for.
- On Windows 11, a transparent native window stays transparent when the computer becomes light or dark.

## 0.7.15 - 2026-12-26

### Added

- `oxy.set_zoom` and `zoom` in `oxy.Window` make everything in the windows larger or smaller. In a page it is the browser's own zoom.
- `oxy.webview.View` shows another website in a part of the window, also one that refuses to be in an `iframe`. It can only be one of `websites`.
- `oxy.on_maximize` sends a message when the window starts or stops to fill the screen, and `oxy.desktop.is_maximized` says it at any time.
- `oxy.desktop.reveal` shows a file in the file manager, selected.
- `own_scripts_only` in `oxy.Window` lets a page run only the scripts that are files of the app.
- `content-visibility: auto` on the rows of a long list in a native app: Oxy draws only the rows near what the window shows.

### Fixed

- On Windows, a link with `target="_blank"` and `window.open` could open a window that did not follow the rules for `websites`. Now they open nothing, as on Linux. `oxy.desktop.open_link` opens a link in the person's browser.
- On Windows, an app that is open twice could start without its settings when the other copy saved at the same moment.
- In a test, a page that loads again did not do the next step, and the test could pass without it.
- In a native test, `.Click` reaches every row of a long list, and gets there sooner.

## 0.7.14 - 2026-12-26

### Added

- `oxy dev` shows what you change. A new style or page comes into the open window, and the app keeps its state. New Blood code opens the app again. A mistake leaves the open window as it is.
- `oxy doctor` looks for everything that Oxy and Blood need on your computer, and says how to get what is missing.
- `oxy init` puts Oxy into a web project that you have already. It finds the web tool and its commands, adds the folder `src-oxy`, and changes nothing else.
- Windows are light or dark, as the person has chosen in the system. Oxy's own theme has colors for both, and a page gets them as `prefers-color-scheme`. `color_scheme` in `oxy.Window` keeps an app light or dark, and `oxy.set_color_scheme` changes it while the app runs.
- A style file can name colors: `body { --brand: #7A1FA2 }` and then `var(--brand)`, also in a prop. [Oxy's own colors](https://oxy.bloodpkgs.org/style#light-and-dark) have names too, so one line changes the main color of every component. `@media (prefers-color-scheme: light)` has the rules for a light window.
- `oxy.Window` has `min_width` and `min_height` for the smallest size, `resizable: false` for a window that keeps its size, and `always_on_top` for one that stays in front of all others. [The docs](https://oxy.bloodpkgs.org/reference) say what Linux can do.
- `oxy.on_file` sends `update` the path of each file that somebody drops on the window or opens with the app, and `files` in `oxy.json` names the kinds of files that a double click opens. [The docs](https://oxy.bloodpkgs.org/desktop#open-files-with-the-app) show how.
- `oxy.desktop.set_progress` shows on the app's button in the taskbar how far some work is, and `oxy.desktop.set_badge` puts a small number on it.
- Every thread can call `oxy.send`. So work that takes long, such as a download or a connection, runs in a `fork` and sends what it has, while the window stays quick. [The docs](https://oxy.bloodpkgs.org/messages#work-that-takes-long) show how.
- `o.form(...)` with `onSubmit` in native apps: Enter in a text field sends the form, and so does a button without a message of its own. While that button is disabled, Enter does nothing.
- A native list with `role: "log"` and `overflow: "auto"` stays at its end when something new comes, unless somebody has scrolled back.
- `\n` at the end of a `.Type` step presses Enter, in both front ends.
- The website has a [showcase](https://oxy.bloodpkgs.org/showcase). Its first app is [a chat](https://github.com/mysbryce/oxy-example-appchat) with a WebSocket server and SQLite.

### Changed

- Oxy needs Blood 0.0.23. Write `toolchain: "0.0.23"` in your `package.blood`, and delete the folder `.blood` in your project, because Blood no longer uses it.
- On a light system, native apps are now light. If the colors in your style file fit only a dark window, use Oxy's colors by name, or write `color_scheme: .Dark` in its `oxy.Window`. For a page that is only dark, that line also makes the title bar dark.
- Text on a button has the color `--on-primary`, and on a button of the variants `secondary`, `outline` and `ghost` the color `--text`. If your style file gives `button` another background, give it a `color` too.
- `oxy create` gives a new app a folder for each job: `state/`, `view/` and `tests/`, next to `main.blood`. Your own app can stay as it is. [The docs](https://oxy.bloodpkgs.org/structure) say what goes where, also when an app grows.

### Fixed

- Two open copies of one app, which `one_window: false` allows, could spoil each other's settings and secrets when both saved at the same moment.
- When an app could not read its settings, the next `save_settings` deleted them. They now stay in the file `settings.unreadable.json`.
- A style file could not name the element `form`.
- In a test of a native app, `.Click` did not scroll a list that has something above it, such as a heading.
- When a test finds nothing to click, it now says what the window shows, and whether the words are there but send no message.

## 0.7.13 - 2026-12-25

### Added

- `oxy create` and `oxy --version` say when there is a newer Oxy. They ask GitHub for its versions, wait at most three seconds, and say nothing without a network.
- Every component of a native app has its own page on the website, with pictures, examples, what it takes, its keys and its look.

### Fixed

- In a native app, a link had a background of its own, and an `ariaLabel` that is longer than the button made the button wide.
- `text-align` in a `th` or `td` also moves a button, a badge or another element in the cell. So the title that sorts a column is over its numbers. This also works from right to left.
- The chosen option of a `select` and a `checked` line of a menu looked like all the others.
- A `combobox` with a chosen option gave the keyboard to that option, so nobody could type into its search.
- A screen reader did not say the `ariaLabel` of a `dialog` or a `drawer`.
- A `button_group` took its lines from a later button when the first one had no `variant`.

## 0.7.12 - 2026-12-25

### Added

- Native apps have charts: `o.chart` with `o.series` draws bars, stacked bars, lines, areas, a pie or a donut, and shows the numbers under the mouse.
- `o.navigation_menu` for the main places of an app, and `o.avatar_group`.
- `aspect-ratio` in style files, and `aspectRatio` as a prop.
- `dir: "rtl"` turns a native window around, for languages that start at the right. Blood does not draw their letters in the right order yet ([blood#2076](https://github.com/anomalyco/blood/issues/2076), [blood#2487](https://github.com/anomalyco/blood/issues/2487)), so only the layout is ready.
- `o.context_menu` opens on Linux too.
- `title` shows a tooltip on every element, and no longer only on some.
- The symbols `chevron.forward` and `chevron.backward`, which point the right way in both directions.

### Fixed

- Text of several lines in the middle or at the right of an element is where it belongs, and no longer at the left.
- A dialog or a drawer gives the keyboard to its first button when it opens. Until now, only a text field in it got it.
- The words of a button that is off and has a symbol no longer show behind it.

### Security

- On Windows, an app without `websites` that runs as administrator could reach the network, because WebView2 ignored our setting there. Now it cannot.

## 0.7.11 - 2026-12-25

### Added

- More components for native apps: `drawer`, `alert_dialog`, `context_menu`, `menubar`, `button_group` with fields, menus and a chosen button in it, `input_group` with icons, texts and buttons, `addon`, `checkbox`, `toggle_switch`, `number_input`, `input_otp`, `data_table`, `resizable`, `carousel` and `separator`.
- A checkbox, a switch and a radio button can have a second line of help, and a border around them with `variant: "card"`. An `avatar` can have a picture, and an `alert` or a `toast` buttons.
- `field` puts the control on the right with `orientation: "horizontal"`.
- Style files know `:first-child`, `:last-child`, `[orientation=...]`, `fit-content`, `overflow: hidden`, and one to four sizes for `padding` and `border-radius`, or one side or corner such as `padding-left`.
- `.RightClick("name")` in a test, for both front ends.
- The docs list the class of every part of a component, and link to the file with all of Oxy's own rules.

### Changed

- `.className()` on a component keeps the component's own class, so its look stays and yours comes on top.
- Props after a menu or a popover, such as `.width(260.0)`, are for the panel that opens.
- A dialog with a `side` slides in.
- The control in a `field` gets a red border while the field shows a mistake.
- `disabled` on an element is for everything in it, like a `fieldset` on the web.

### Fixed

- An element with `overflow: auto` takes clicks.
- A slider with a `step` such as 0.1 no longer jumps back to its start at a whole number.
- In a test of a native app, the computer's own mouse no longer ends a hover.

## 0.7.10 - 2026-12-24

### Added

- `close_to_tray: true` in `oxy.Window`: closing the window only hides it while the app has an icon in the tray. A native app on Linux still ends.
- Native apps show pictures: `o.img(.{ src: "assets/cat.png", alt: "A grey cat" })`, from PNG and JPEG files. `oxy build` copies the folder `assets` next to the program.
- `o.hover_card` shows more about something while the mouse rests on it.
- The docs have a search, in every language. Ctrl+K opens it.

### Changed

- On Windows, a click on the tray icon shows the window when it is hidden.

## 0.7.9 - 2026-12-24

### Added

- The `oxy` command is ready to download, for Windows and Linux.
- The docs have a website, [oxy.bloodpkgs.org](https://oxy.bloodpkgs.org/), in English, Thai, Japanese, Chinese and Spanish.
- `oxy create` asks what to make, one question at a time in the terminal: native or webview, and for a web page the framework, the language and the package manager. It has all of [Vite](https://vite.dev/)'s own templates, from React, Vue and Svelte to plain TypeScript, each with a small app that uses the state and messages.
- `--native`, `--webview` and `--vite TEMPLATE` answer the questions in the command, for scripts and AI agents.
- `oxy --version` says which version it is.
- In a test of a webview app, `.Type` also chooses in a `<select>`.

### Changed

- `oxy new` is now the same command as `oxy create`. A native app without questions is `oxy create NAME --native`.
- A new app uses the version of Oxy that made it, and stays with it. Before, it followed `main`. The [reference](https://oxy.bloodpkgs.org/reference.html) says how to get a newer one.
- Under `oxy test`, each test has its own settings, secrets and files, which are deleted afterwards. A file dialog answers `.None` there instead of waiting for a person.

### Fixed

- `oxy key` could put a new key in the place of the old one when the disk failed for a moment. Apps that people had installed could then never update again.
- A test changed the settings that the app had saved on that computer.
- In a `field`, a combobox and a date picker have the name of the field, so screen readers and tests can find them.

## 0.7.8 - 2026-12-24

### Added

- `types` in `oxy.json`: `oxy` writes the TypeScript types of the app's state and messages into that file.
- `examples/react`, an app made with Vite, React and TypeScript.

### Changed

- `oxy new my-app --webview` puts the Blood code in `src-oxy/` and the page in `src-webview/`, and `oxy` runs the web tool there. Apps with the old layout still work.

### Fixed

- `oxy build` works when the web tool has not made its folder yet. Before, the first build in a fresh clone failed.

## 0.7.7 - 2026-12-24

### Added

- Native apps have about 40 components: menus, dialogs, tabs, a combobox, a date picker, tables, short messages and more. `examples/components` shows all of them, and a `.style` file can change each part.
- `variant` and `size` on native elements, and `[variant=...]`, `[size=...]`, `:disabled`, `text-align`, `box-shadow`, `min-width` and similar names, and `100%` for `width` and `height` in style files.
- `oxy.send_after` sends a message to `update` later.
- `oxy.native.check` turns the mouse wheel to reach a control that is outside the window.

### Fixed

- The installer's window says that it failed when the old app still runs after a minute. Before, it went on and could leave the app half replaced.

## 0.7.6 - 2026-12-24

### Added

- Installed apps can update themselves with `oxy.update`. `oxy key` makes a key, `oxy build` signs each version with it, and an app installs only what that key has signed.
- An app can open from a link such as `my-app://open`: `links` in `oxy.json`, and `oxy.on_link` in `main`.

### Fixed

- `oxy build setup` works more than once in the same app. Before, only the first build made a `setup.exe`.

## 0.7.5 - 2026-12-24

### Added

- `oxy build setup` makes `setup.exe` on Windows: one file with a window that installs the app and opens it. `oxy installer` puts that window into your app as a folder, so that you can design it.
- Native apps can use their own fonts, with `@font-face` and `font-family` in a `.style` file. `oxy build` packs the files.
- Native apps can draw: `o.canvas` gives a function a `Canvas` with `fillStyle` and `fillRect`.

### Fixed

- `oxy new` can be asked again after the disk was full. Before, a half-made folder stood in its way.

## 0.7.4 - 2026-12-24

### Changed

- **Every app has to change one line.** Oxy needs Blood 0.0.22: change `toolchain` in `package.blood`, and run `blood pkg update`.
- `oxy.json` needs a `page` in a webview app, also when it is `web`. A native app can have the file too.
- `oxy build` puts the app in `release/<name>/`, and its installers next to that folder.

### Added

- `oxy build` makes installers: an `.msi` for Windows and a `.deb` for Linux. It also makes a portable version for each. `oxy build msi`, `deb` or `portable` makes only one.
- `oxy.json` has a `title`, a `publisher` and a `description`, which people see when they install the app. `icon.png` next to it is the app's picture.
- A built app on Windows opens no console window and does not need `VCRUNTIME140.dll`. Without WebView2 it says so, and offers to download it.

## 0.7.3 - 2026-12-24

### Added

- `oxy.desktop` has menus: `set_menu` shows a bar in the window, `show_menu` opens one at the mouse, and `set_tray` puts an icon with a menu in the tray. A native app on Linux has only the tray icon for now.

## 0.7.2 - 2026-12-24

### Added

- `oxy.desktop` keeps passwords and tokens encrypted: `save_secret`, `load_secret` and `delete_secret`. Windows encrypts them for the person's account. On Linux they go into the desktop's keyring.

## 0.7.1 - 2026-12-24

### Added

- An app can open more windows: `oxy.open_window` and `oxy.close_window`. All of them show the same state. A native `view` reads `o.window`, and a page reads `oxy.window`, to know which one it is.
- A test can use every window: `.Window("settings")` does the next steps in that one.

## 0.7.0 - 2026-12-24

### Changed

- **A native app has to change one line.** Its messages need `std.Json`, as in a webview app: `@derive(std.Json) enum Msg { ... }`.

### Added

- `oxy.desktop` can keep settings (`save_settings`, `load_settings`), use the clipboard (`write_clipboard`, `read_clipboard`), open links, files and folders in their own programs (`open_link`, `open_path`), start the app with the computer (`start_with_computer`), and write a log file (`log`).
- `oxy.desktop.shortcut` sends the app a message when the person presses some keys, whichever program they use. On Linux it needs X11.
- `oxy.send` sends a message to `update` from the app's own code, also before the window opens.
- New apps from `oxy new` can use `oxy.desktop` at once.

## 0.6.0 - 2026-12-24

### Changed

- **Every app has to change two lines.** Write `provide { oxy.webview.Host }` in place of `oxy.webview.WebviewSys`, and `allow_ffi: true` on the `Dep` of `oxy`.
- Opening an app again shows the window that is open already. `one_window: false` in `oxy.Window` opens one more, as before. A native app on Linux always opens one more.
- The window comes back where it was, and as large as it was. On Linux only its size comes back, and only for a webview app.
- The developer tools no longer open in an app that `oxy build` made.

### Added

- `oxy new` writes an `AGENTS.md`, which tells an AI agent how to work in the app.
- A page can send a message with one value as `oxy.send({ Rename: "Ann" })`.

### Fixed

- On Windows, a page gets the keyboard as soon as its window opens. Before, a person had to click in the page first.

## 0.5.1 - 2026-12-24

### Added

- Plugins: an app can use functions from any Blood package, and names the ones that its page may call. `examples/plugin` shows one from another repository.
- `call.attempt`: like `call.handle`, for functions that can fail. The page gets the error as text.

## 0.5.0 - 2026-12-24

### Added

- `websites` in `oxy.Window`: the websites that a page may load from, send to and go to.
- `oxy.files`: `folder(path)` and `file(name)` keep a file name from the page inside one folder.

### Changed

- A page reaches no other website unless the app lists it in `websites`. Pages that load a font, a script or data from the internet need this list now.
- WebRTC is off in every page.
- On Windows, `oxy dev` with a dev server keeps the page's data in a folder of its own, `WebView2-dev`.

### Fixed

- On Windows, an app that started again soon after a crash could stop with the error -2147024726. The window now waits until the old browser has closed.

## 0.4.0 - 2026-12-24

### Added

- `oxy test`: runs an app's tests, with no other test library. `oxy new` makes a unit test and an end-to-end test.
- End-to-end tests in Blood: `oxy.native.check`, `oxy.webview.check` and `oxy.webview.check_serve` open the app's real window, and click, type and read in it with a list of `oxy.Step`.

## 0.3.0 - 2026-12-24

### Added

- `oxy.desktop`: file dialogs (`open_file`, `open_folder`, `save_file`) and notifications (`notify`), for both front ends.
- `title_bar: false` in `oxy.Window`: an app draws its own title bar. `data-oxy-drag` in a page, or `app-region: drag` in a native app, marks what moves the window, and `oxy.desktop` has `minimize`, `toggle_maximize` and `close`.
- `transparent: true` in `oxy.Window`: the window shows what is behind it wherever the app draws no background.
- Native buttons take `ariaLabel`, so that a screen reader can name a button that shows only a symbol.
- Linux: `oxy.webview` and the `oxy` command work there, with WebKitGTK. Native apps wait for a fix in Blood ([blood#229](https://github.com/anomalyco/blood/issues/229)).

### Changed

- A native app's `main` now says `provide { oxy.native.Host }` instead of `provide { ui.WindowHost }`, and its `Dep` on `oxy.native` needs `allow_ffi: true`.

## 0.2.0 - 2026-12-24

### Added

- The `oxy` command: `oxy new` makes an app, `oxy dev` runs it, and `oxy build` makes the release version.
- Style files: `oxy dev` and `oxy build` link every `.style` file in the app, and show the file and line of a mistake.
- Web tools: `oxy dev` can start a dev server and show its page, and `oxy build` can run a build command.
- `oxy.webview.run` and `serve` accept `app:FOLDER`, a folder next to the program.

### Changed

- Style files are read by the new package `oxy.style`: write `oxy.style.sheet` and `oxy.style.Sheet` in place of `oxy.native.style` and `oxy.native.Sheet`.

## 0.1.0 - 2026-12-24

### Added

- Native components: headings, text, buttons, text fields, checkboxes, switches and lists. They use HTML tag names, React prop names and style files.
- One app for both front ends: `oxy.native.run` and `oxy.webview.run` take the same window, state and `update` function.
- `oxy.webview`: open a window on Windows that shows a local HTML folder or a running dev server.
- `oxy.call(name, args)`: a page can call the Blood functions that the app allows, and gets the answer as a promise.
