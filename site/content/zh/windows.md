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

## 放大所有内容

`oxy.Window` 里的 `zoom` 决定窗口中所有内容的大小。要在应用运行时修改它，请在 `update` 中调用 `oxy.set_zoom`：

[code]

它对应用的所有窗口都有效。Oxy 不会把它保留到下次启动，所以请和你的设置一起保存。在网页中，这是浏览器真正的缩放，因此 `resize` 事件、`clientX` 和 `position: fixed` 都保持正确，而 CSS 的 `zoom` 做不到这一点。网页可以用 0.25 到 5，原生窗口可以用 0.75 到 1.6。

## 自己画标题栏

`title_bar: false` 会隐藏系统的标题栏。窗口仍然可以移动、调整大小、贴靠到屏幕一侧。标出用来拖动窗口的部分，再让按钮调用 `oxy.desktop.minimize`、`toggle_maximize` 和 `close`：

[code]

在原生应用里，`.style` 文件中的 `app-region: drag` 有同样的作用。

窗口占满屏幕时，最大化按钮需要换一个图标。每次状态改变，`oxy.on_maximize` 都会发送一条消息，把窗口拖到屏幕顶部时也一样：

[code]

使用 `serve` 时没有消息。这时请在每次 `resize` 事件之后，通过网页的函数查询 `oxy.desktop.is_maximized()`。

## 透明窗口

设置 `transparent: true` 后，应用没有画背景的地方会露出窗口后面的内容。

Linux 上的原生应用还不支持这两项，因为 Blood 的 `ui` 包没有提供在那里修改窗口的方法。两者的示例见 [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar)。
