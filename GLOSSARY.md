# Glossary

Words we use in Oxy's code and docs. Use the same word for the same thing everywhere.

## Oxy

- **App:** a desktop program that someone builds with Oxy.
- **Front end:** the part of an app that people see. An app uses one of two: native or webview.
- **Native front end:** a front end made of Oxy components and drawn by `pkg/ui`. It uses no HTML.
- **Webview front end:** a front end made of HTML, CSS and JavaScript and shown in a webview.
- **State:** the data an app shows. Only `update` changes it.
- **Message:** what a person did, such as `Add`. Each one goes to `update`.
- **Component:** a ready-made piece of native interface, such as a card, tabs or a date picker. It is made of elements.
- **Element:** one piece of the tree that a native `view` returns, such as `o.button("Add")`.
- **The app's own window:** the window that `run` opens. The app ends when it closes. `oxy.open_window` opens the others.
- **Link:** what `oxy dev` and `oxy build` do before they build: they write the app's style files, or the address of its page, into `linked.blood`.
- **Style file:** a `.style` file that sets how native components look. It follows CSS syntax but supports only part of it, so do not call it CSS.
- **Bridge:** the connection that lets JavaScript in a webview call Blood functions and get answers back.
- **Plugin:** a Blood package, often from another repository, that adds functions to an app. The app still names each function that its page may call.
- **Installer:** the file people run to install an app.
- **Color token:** a named color, such as `primary` or `surface`. Use the name in code, not the hex value.

## Webviews

- **Webview:** a browser view that the operating system provides and an app can show inside its window.
- **WebView2:** the webview on Windows.
- **WKWebView:** the webview on macOS.
- **WebKitGTK:** the webview on Linux.

## Blood

- **Blood:** the programming language Oxy is written in. See [blood-lang.org](https://blood-lang.org/).
- **`pkg/ui`:** Blood's library for native windows. It draws on the graphics card.
- **Package:** a folder of Blood code with a `package.blood` file.
- **Workspace:** a group of packages listed in a `workspace.blood` file.
- **Capability:** permission for a package to use something, such as files or the network. Packages have none by default.
- **FFI (foreign function interface):** the way Blood code calls C code, and C code calls Blood.

## Safety rules

- **Rule:** a line in the app's Blood code that lets a page do something: a function, a website or a folder. Everything else is refused.
- **Content Security Policy (CSP):** the browser's own list of what a page may load. Oxy makes it from the app's websites.

## Updates

- **Key:** what a developer signs new versions with. `oxy key` makes it. The private half stays with the developer, and the public half is in `oxy.json`.
- **Release:** one signed version of an app for one system. `oxy build` describes it in a file such as `update-windows.json`.

## Tests

- **Unit test:** calls an app's own functions, with no window.
- **End-to-end test:** opens the app's real window, and uses it as a person would.
- **Step:** one thing that an end-to-end test does or waits for, such as a click.

## Windows

- **COM (Component Object Model):** the Windows system for using objects across languages. WebView2 uses it.
- **HWND:** the Windows handle that identifies one window.
