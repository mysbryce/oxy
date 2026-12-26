# 测试应用

测试功能就在 Blood 和 Oxy 里，不需要另外安装。`oxy test` 会运行 `*_tests.blood` 文件里的所有测试。

## 测试一个函数

`update` 是普通的函数。测试调用它，然后检查状态：

[code]

## 测试整个应用

端到端测试会打开真实的窗口，用真实的点击和按键操作它：

[code]

原生应用用同样的方式调用 `oxy.native.check`，传入 `view` 和 `STYLE`。使用 `serve` 的应用则用 `oxy.webview.check_serve`。

| 步骤 | 作用 |
|---|---|
| `.Click("Add")` | 点击控件，复选框也一样 |
| `.RightClick("notes.txt")` | 用鼠标右键点击 |
| `.Type("Name", "Ann")` | 替换输入框里的文字，或在网页的 `<select>` 里选择一项 |
| `.Type("Message", "Hi\n")` | 做同样的事，然后按 Enter |
| `.See("Saved")` | 等到窗口里出现这些文字 |
| `.Gone("Loading")` | 等到这些文字消失 |
| `.Window("settings")` | 在另一个窗口里做后面的步骤 |

控件的名字就是屏幕阅读器读出的内容：它的文字、标签或 `aria-label`。每一步最多等五秒，所以不用写等待时间。某一步失败时，测试会告诉你是第几步，以及当时窗口里显示了什么：

[code]

## 值得知道的事

- `oxy test -k buttons` 只运行名字里含有这个词的测试。
- 测试有自己的数据，不会改动真实应用保存的内容。
- 测试时没有人能选择文件，所以文件对话框会返回 `.None`，就像用户取消了一样。
- 测试需要屏幕。在 Linux 服务器上请使用 `xvfb-run oxy test`。
- 窗口不会比屏幕大。如果控件显示不下，测试会告诉你。
- `main` 在 `run` 之前做的事，例如 `oxy.on_maximize`，只有测试自己也做时才会发生。
- Blood 会在 30 秒后停止测试。在较长的 `test` 上一行写 `@timeout(ms: 120000)`，可以给它更多时间。
- `.See` 只读取你的网页，不会读取 `oxy.webview.View` 中的网站。
