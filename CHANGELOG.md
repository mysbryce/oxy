# Changelog

Changes that matter to people who use Oxy, newest first. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow [Semantic Versioning](https://semver.org/).

## Unreleased

### Added

- One app for both front ends: `oxy.native.run` and `oxy.webview.run` take the same window, state and `update` function.
- `oxy.webview`: open a window on Windows that shows a local HTML folder or a running dev server.
- `oxy.call(name, args)`: a page can call the Blood functions that the app allows, and gets the answer as a promise.
