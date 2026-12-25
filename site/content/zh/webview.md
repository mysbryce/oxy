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

## 浅色和深色

页面和普通网站一样，通过 `prefers-color-scheme` 得到系统的设置，标题栏也会跟着变。CSS 的 `light-dark()` 可以为两种情况各写一个颜色：

[code]

如果页面只有深色，就在 `oxy.Window` 中设置 `color_scheme: .Dark`，这样标题栏也是深色的。应用运行时要同时改变两者，在 `update` 中调用 `oxy.set_color_scheme`。

## 哪些功能可用

webview 在 Windows 上是 WebView2，在 Linux 上是 WebKitGTK，所以较新的 Web 功能可能略有差别。网页存在 `localStorage` 里的内容，下次启动时还在。开发时按 F12 可以打开开发者工具，在 `oxy build` 生成的应用里则打不开。
