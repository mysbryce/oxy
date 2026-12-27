# 安装 Oxy

Oxy 由一个 `oxy` 命令和几个 Blood 包组成，应用会自己下载这些包。你需要先装好 Blood 和 C 编译器。

> [!WARNING]
> Blood 还处在 pre-alpha 早期，经常变动。Oxy 适用的版本是 0.0.25，请务必使用这个版本。

## 需要准备什么

::: windows
- 64 位的 Windows 10 或 11
- Blood 0.0.25，按照 [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md) 安装
- Clang 16 或更新版本，以及 Visual Studio Build Tools，其中要有 C++ 工作负载和 Windows SDK

webview 应用用到的 WebView2，Windows 已经自带。
:::
::: linux
- Ubuntu 24.04 或类似的系统
- Blood 0.0.25，按照 [Blood 的 README](https://github.com/anomalyco/blood#readme) 安装
- Clang 和 webview 的开发文件：

[code]

原生应用还需要其他软件包，以及用 Vulkan 绘图的 [wgpu-native](https://github.com/gfx-rs/wgpu-native) 29 版。请像下面这样只使用它的 `.a` 文件，它会成为应用的一部分，用户不必再安装：

[code]

Fedora 暂时还不能用。
:::
::: macos
Oxy 还不能在 macOS 上运行。我们计划支持它：网页用 WKWebView，原生应用用 Metal。
:::

## 获取命令

从[最新版本](https://github.com/mysbryce/oxy/releases/latest)下载 `oxy`，放到 `blood` 所在的文件夹，这个文件夹已经在 `PATH` 里了：

::: windows
[code]
:::
::: linux
[code]
:::

也可以从源代码构建。在 Linux 上去掉 `.exe`。

[code]

## 检查能不能用

`oxy doctor` 会检查电脑上有没有上面列出的所有东西，并告诉你如何安装缺少的部分。

[code]

屏幕上会打开一个带计数器的小窗口。第一次启动比较慢，因为 Blood 要把所有东西构建一遍。

## 出问题时

| 看到的内容 | 解决办法 |
|---|---|
| `refused external package "ui"` | Visual Studio 不在 `Program Files` 里。请使用它的 Developer PowerShell。 |
| `There is no package.blood here` | 先进入应用所在的文件夹。 |
| 应用提示需要 `libwebkitgtk` | 安装上面列出的软件包。 |
| Blood 因为 `clang`、链接器或头文件的错误而停止 | 运行 `oxy doctor`，它会说明缺少什么。 |
