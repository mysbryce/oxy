# 第一个应用

只要几分钟，你就能做出一个计数器，修改它，再给它写测试。先决定界面用哪种方式，因为 `oxy create` 会按你的选择生成文件。

| | 原生 | Webview |
|---|---|---|
| 用什么写窗口 | Blood | HTML、CSS 和 JavaScript |
| 由谁绘制 | Oxy，直接用显卡绘制 | 系统的 webview |
| 适合 | 小而快的工具 | 已有网页，或想用 Web 库的应用 |
| 支持的系统 | Windows | Windows 和 Linux |

## 创建应用

[code]

它会问应用的名字，以及窗口用哪种方式做。如果选网页，还会问框架、语言和包管理器。在脚本里，或者让 AI 智能体来做时，把这些写在命令里，它就不会提问：

[code]

`oxy new` 是同一个命令。下面是最常修改的文件，全部文件见[应用的文件夹](structure.md)。

| | 原生 | Webview |
|---|---|---|
| 状态和消息 | `state/state.blood` | `src-oxy/state/state.blood` |
| 窗口显示的内容 | `view/view.blood` | `src-webview/index.html` |
| 外观 | `view/app.style` | `src-webview/style.css` |
| 窗口的测试 | `tests/window_tests.blood` | `src-oxy/tests/window_tests.blood` |

## 运行

[code]

`oxy dev` 会打开应用，关闭窗口后结束。工作时让它一直开着，它会监听文件变化，并显示每次改动：

| 你改了 | 会发生什么 |
|---|---|
| 样式文件 | 打开的窗口换上新样式 |
| 页面 | 页面重新加载。如果用了 Vite 这样的 Web 工具，则由该工具完成 |
| Blood 代码 | Oxy 构建应用并重新打开，状态从头开始 |

前两种情况下，应用的状态会保留。出错时，终端里会显示错误，打开的窗口保持原样，直到你改好为止。

## 修改

每个应用都有状态、消息，以及改变状态的 `update`。下面添加一个用来减一的按钮。在 `state/state.blood` 里添加一条消息，并写明它做什么：

[code]

然后从窗口发送这条消息。原生应用在 `view/view.blood` 里加一行：

[code]

webview 应用在 `src-webview/index.html` 里加上：

[code]

## 测试

测试会打开真实的窗口，像人一样操作它。把下面的代码加到 `tests/window_tests.blood`，然后运行 `oxy test`。这段代码适用于原生应用。如果是 webview 应用，请复制已有的测试，再修改其中的步骤。

[code]

## 交给别人使用

[code]

`release` 文件夹里会有应用、安装程序和便携版。详情见[制作安装程序](installers.md)。

AI 智能体也可以参与开发，`AGENTS.md` 会告诉它有哪些命令和文件。
