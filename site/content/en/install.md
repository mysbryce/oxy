# Install Oxy

Oxy is one command, `oxy`, and a few Blood packages that your app downloads by itself. You need Blood and a C compiler.

> [!WARNING]
> Blood is in early pre-alpha and changes often. Oxy works with version 0.0.23. Use exactly that one.

## What you need

::: windows
- Windows 10 or 11, 64-bit
- Blood 0.0.23, installed as in [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md)
- Clang 16 or newer, and Visual Studio Build Tools with the C++ workload and a Windows SDK

Windows already has WebView2, which webview apps use.
:::
::: linux
- Ubuntu 24.04 or a similar system
- Blood 0.0.23, installed as in the [Blood README](https://github.com/anomalyco/blood#readme)
- Clang and the webview's development files:

```sh
sudo apt install clang libwebkitgtk-6.0-dev
```

Native apps do not build on Linux yet, because of [a bug in Blood](https://github.com/anomalyco/blood/issues/229). Webview apps do. Fedora does not work yet.
:::
::: macos
Oxy does not run on macOS yet. It is planned, with WKWebView for pages and Metal for native apps.
:::

## Get the command

Download `oxy` from the [latest release](https://github.com/mysbryce/oxy/releases/latest) and put it next to `blood`, in a folder that is on your `PATH` already:

::: windows
```powershell
irm https://github.com/mysbryce/oxy/releases/latest/download/oxy-windows-x64.exe `
  -OutFile (Join-Path (Split-Path (Get-Command blood).Source) oxy.exe)
```
:::
::: linux
```sh
oxy="$(dirname "$(command -v blood)")/oxy"
curl -fLo "$oxy" https://github.com/mysbryce/oxy/releases/latest/download/oxy-linux-x64
chmod +x "$oxy"
```
:::

Or build it from its source. On Linux, leave out `.exe`.

```sh
git clone https://github.com/mysbryce/oxy
cd oxy
blood pkg fetch
blood build oxy.cli.main --release -o oxy.exe
```

## Check that it works

`oxy doctor` looks for everything in the list above on your computer, and says how to get what is missing.

```sh
oxy doctor
oxy create hello --webview
cd hello
oxy dev
```

A small window with a counter opens. The first start takes longer, because Blood builds everything once.

## When it does not work

| What you see | What to do |
|---|---|
| `refused external package "ui"` | Visual Studio is outside `Program Files`. Use its Developer PowerShell. |
| `There is no package.blood here` | Go to the folder of your app first. |
| The app needs `libwebkitgtk` | Install the package from the list above. |
| Blood stops with an error about `clang`, a linker or a header | Run `oxy doctor`. It says what is missing. |
