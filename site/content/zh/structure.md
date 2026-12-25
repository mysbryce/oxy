# 应用的文件夹

`oxy create` 给每个应用创建相同的文件夹。熟悉了一个应用，打开下一个也能很快找到东西。

## 原生应用

[code]

## webview 应用

这里用页面代替 `view/`。页面是一个普通的 Web 项目，所以有自己的文件夹：

[code]

[使用 Vite 时](web-tools.md)，`src-webview/` 里是框架的文件。

## 应用变大以后

| 要添加的内容 | 放在哪里 |
|---|---|
| 窗口的一部分，例如设置 | `view/settings.blood`，外观写在 `view/settings.style` |
| 应用需要知道的新内容 | 每个主题一个文件，例如 `state/tasks.blood` |
| 服务器、文件，或另一个线程里的工作 | `services/`，例如 `services/connection.blood` |
| 图片 | `assets/` |
| 字体 | `fonts/` |

函数的测试放在该函数旁边。只有需要窗口的测试才放进 `tests/`。

一个应用的所有 Blood 文件都以相同的 `namespace` 开头，所以不用 import 就能使用其他文件里的内容。把文件移到另一个文件夹，也不用修改其中的任何内容。测试和样式文件放在哪个文件夹里，`oxy` 都能找到。

[聊天应用](showcase.md)也使用这些文件夹，可以把它当作一个更大的例子来看。

> [!NOTE]
> `oxy` 只认识 `src-oxy/` 和 `src-webview/` 这两个名字。其他名字只是建议，把所有 Blood 文件放在一个文件夹里的应用仍然可以正常使用。
