# Oxy

A lightweight, cross-platform desktop application framework built with [Blood](https://blood-lang.org/).

> **Oxy is not usable yet.** We are at the start. See the [plan](PLAN.md) for what comes next.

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
