# Oxy

A lightweight, cross-platform desktop application framework built with [Blood](https://blood-lang.org/).

> **Oxy is not ready for real apps yet.** You can try it on Windows. See the [plan](PLAN.md) for what comes next.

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

## Try it on Windows

1. Install Blood and the tools it needs: follow [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md).
2. Build the `oxy` command, then put `oxy.exe` in a folder that is on your `PATH`:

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

`oxy new my-app --webview` makes an app that shows a web page. `oxy build` makes the release version in the folder `release`.

### Use a web tool

A webview app has an `oxy.json`. Only `page` is needed, and the rest is for tools such as Vite:

```json
{
  "page": "dist",
  "dev": "npm run dev",
  "devUrl": "http://localhost:5173",
  "build": "npm run build"
}
```

`oxy dev` runs `dev`, waits for `devUrl` and shows it. `oxy build` runs `build` and copies the folder `page` next to the program.

## Documents

- [Plan](PLAN.md): what we are building, in order
- [Changelog](CHANGELOG.md): what changed in each version
- [Glossary](GLOSSARY.md): what our words mean
- [Contributing](CONTRIBUTING.md): how to help
- [Code of conduct](CODE_OF_CONDUCT.md): how we treat each other
- [Security](SECURITY.md): how to report a security problem

## License

Oxy is licensed under either of these, at your choice:

- [MIT](LICENSE-MIT)
- [Apache License 2.0](LICENSE-APACHE-2.0)
