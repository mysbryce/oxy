# 显示网页

webview 应用在系统自带的 webview 里显示网页，所以应用体积很小。网页通过一个叫 `oxy` 的对象和 Blood 通信。

## 显示状态

`oxy.onState` 会立即运行一次你的函数，之后每次状态变化都再运行：

[code]

它返回一个用来停止接收的函数。把状态里的文字放进网页时要用 `textContent`，绝不要用 `innerHTML`，因为用户可能输入 HTML。

## 发送消息

[code]

网页只能发送枚举里有的消息，其他的一律拒绝。

## 改为调用函数

有些网页自己保存状态，只需要得到结果。这时用 `oxy.webview.serve` 代替 `run`。网页能调用的，只有 `match` 里写出名字的函数：

[code]

[code]

对于可能失败的函数，用 `attempt` 代替 `handle`。函数失败时，网页里的 Promise 也会失败，并带上原因。

## 在网页旁边显示另一个网站

很多网站不允许自己出现在 `iframe` 里。`oxy.webview.View` 可以把这样的网站显示在窗口的一部分，位于网页的前面。里面只能是你列出的[网站](safety.md#websites)，点击其中的链接时也一样。这个网站接触不到你的网页和函数：

[code]

在 `match` 中，可能失败的函数要和 `try` 一起放在闭包里。包含 `match` 的函数也要写上 `needs { oxy.webview.WebviewSys }`：

[code]

视图不会跟着网页移动。所以在它该在的位置放一个空元素，并在这个元素移动时告诉 Blood：

[code]

如果网页可以滚动，或者元素因为别的原因移动，也要调用 `place`。

使用 `run` 时，网页不调用函数，而是发送消息，例如 `Website(oxy.webview.Place)`，再由 `update` 打开视图。`update` 的 `needs` 中要有 `oxy.webview.WebviewSys`。网页重新加载后，状态还在，视图却没有了，所以让网页每次启动时都发送这条消息。

`navigate` 前往另一个地址，`scroll` 滚动到网站中的某个位置。如果网页的菜单需要显示在前面，先调用 `hide`，之后再调用 `show`。`close` 会关闭视图，网页重新加载时视图也会关闭。要求打开新窗口的链接，例如带有 `target="_blank"` 的链接，在视图和你的网页中都不起作用。要在用户的浏览器中打开，请使用 `oxy.desktop.open_link`。

## 浅色和深色

页面和普通网站一样，通过 `prefers-color-scheme` 得到系统的设置，标题栏也会跟着变。CSS 的 `light-dark()` 可以为两种情况各写一个颜色：

[code]

如果页面只有深色，就在 `oxy.Window` 中设置 `color_scheme: .Dark`，这样标题栏也是深色的。应用运行时要同时改变两者，在 `update` 中调用 `oxy.set_color_scheme`。

## 哪些功能可用

webview 在 Windows 上是 WebView2，在 Linux 上是 WebKitGTK，所以较新的 Web 功能可能略有差别。网页存在 `localStorage` 里的内容，下次启动时还在。开发时按 F12 可以打开开发者工具，在 `oxy build` 生成的应用里则打不开。
