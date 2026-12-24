# 窗口

`oxy.Window` 描述一个窗口，必填的只有 `id` 和 `title`。

[code]

下面两点不需要任何设置：

- 再次打开应用时，会显示已经打开的窗口。
- 窗口会回到原来的位置，大小也不变。在 Linux 上只恢复大小。

## 打开另一个窗口

[code]

所有窗口显示同一份状态，在一个窗口里做的修改会立刻出现在其他窗口里。它们也使用同一个 `view` 或网页，靠 `id` 区分：

| | 如何区分 |
|---|---|
| 原生 | 在 `view` 里写 `if o.window == "settings" { ... }` |
| Webview | 在网页里写 `if (oxy.window === "settings")` |

网页也可以跳到另一个文件：`location.replace("settings.html")`。第一个窗口关闭后，应用就结束了。

## 自己画标题栏

`title_bar: false` 会隐藏系统的标题栏。窗口仍然可以移动、调整大小、贴靠到屏幕一侧。标出用来拖动窗口的部分，再让按钮调用 `oxy.desktop.minimize`、`toggle_maximize` 和 `close`：

[code]

在原生应用里，`.style` 文件中的 `app-region: drag` 有同样的作用。

## 透明窗口

设置 `transparent: true` 后，应用没有画背景的地方会露出窗口后面的内容。

Linux 上的原生应用还不支持这两项，因为 Blood 的 `ui` 包没有提供在那里修改窗口的方法。两者的示例见 [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar)。
