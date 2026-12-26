# 使用系统功能

`oxy.desktop` 提供网页或窗口自己做不到的功能，例如文件、通知、菜单和托盘。两种前端使用同一套函数，新建的应用可以直接在 `update` 里调用。

[code]

大多数函数都可能失败，所以要像这里的 `catch` 一样，写明失败后怎么办。

## 有哪些功能

| 用途 | 函数 |
|---|---|
| 让用户选择文件或文件夹 | `open_file`, `open_folder`, `save_file` |
| 把设置留到下次启动 | `save_settings`, `load_settings` |
| 加密保存密码或令牌 | `save_secret`, `load_secret`, `delete_secret` |
| 剪贴板 | `write_clipboard`, `read_clipboard` |
| 用其他程序打开，或显示文件的位置 | `open_link`, `open_path`, `reveal` |
| 在任何程序里都有效的快捷键 | `shortcut`, `remove_shortcut` |
| 菜单和托盘 | `set_menu`, `show_menu`, `set_tray` |
| 任务栏上的进度和数字 | `set_progress`, `set_badge` |
| 登录系统时自动启动 | `start_with_computer`, `starts_with_computer` |
| 通知和日志文件 | `notify`, `log` |
| 自制标题栏上的按钮 | `minimize`, `toggle_maximize`, `is_maximized`, `close` |

想了解其中一个函数，可以运行 `blood show oxy.desktop.open_file`。

## 让用户选择文件

[code]

应用会一直等到用户选完。`.None` 表示用户取消了。

## 用应用打开文件

用户可以把文件拖到窗口上，也可以双击文件。在 `main` 里的 `run` 之前调用下面的函数，`update` 就会以消息的形式收到每个文件的路径：

[code]

要支持双击，请在 `oxy.json` 里写上文件的扩展名，例如 `list.note` 对应 `"files": ["note"]`。安装后，应用会成为能打开这类文件的程序之一，不会取代用户以前选好的程序。如果应用已经打开，文件会交给它，不会再启动第二个。

页面自己不能发送这个消息，所以收到的路径一定是用户选的。在 Windows 上，页面可以用 `preventDefault` 把拖进来的文件留给自己。在 Linux 上，文件总是交给应用。

## 菜单

菜单由若干行组成，每一行发送一条消息：

[code]

`show_menu` 接收同样的行，在鼠标位置打开菜单。`set_tray(WINDOW, lines)` 把它们放到托盘图标上。勾选状态变化后，要再调用一次。

## 留在托盘里

在 `oxy.Window` 里写上 `close_to_tray: true`，关闭窗口就只是把它隐藏，应用会继续运行：

[code]

应用必须先有托盘图标。没有图标的话，窗口关闭后就没有办法再打开，所以应用会直接退出。在 Windows 上，点击图标也会显示窗口。

## 在任务栏显示进度

应用在任务栏上的按钮可以显示工作进行到哪里，这样用户在使用别的应用时也能看到。按钮上还可以有一个小数字，例如新消息的数量：

[code]

不知道要多久的工作用 `.Running`，`.Failed` 会让按钮变红。传入 `0` 会去掉数字。在 Windows 上，数字最多显示到 99。

## Linux 上的差别

- 快捷键只能在 X11 上使用，因为 Wayland 不允许。
- 保存机密需要密钥环，例如 GNOME Keyring 或 KWallet。没有密钥环时，`save_secret` 会失败，而且什么都不保存。
- GNOME 要有 AppIndicator 扩展才会显示托盘图标。Ubuntu 已经自带。
- 原生应用收不到拖到窗口上的文件，每次双击都会打开一个新窗口。
- 原生应用即使写了 `close_to_tray`，关闭窗口后也会退出。
- 只有文件管理器支持时，`reveal` 才会选中文件，例如 GNOME 和 KDE 的文件管理器。否则它会打开所在的文件夹。
- 进度和数字只出现在支持它们的 dock 上，例如 Ubuntu 和 KDE 的，而且应用必须是通过 `.deb` 安装的。
