# 案例展示

用 Oxy 做的应用，附带全部代码。你可以阅读、运行，或者以它为起点做自己的应用。

## Appchat

和同一台服务器上的所有人聊天。窗口是原生的，消息通过 WebSocket 传送，服务器把它们保存在 SQLite 里。

![聊天窗口，里面有三个人的消息。自己的消息是蓝色的，在右边](pictures/appchat.png)

应用、服务器和它们之间的消息，全部用 Blood 编写。代码在 [mysbryce/oxy-example-appchat](https://github.com/mysbryce/oxy-example-appchat)。

### 试一试

你需要 Windows 和 [Oxy](install.md)。先启动服务器：

[code]

然后在第二个终端里打开应用。想和自己聊天，就在第三个终端里再打开一次：

[code]

### 从中可以学到什么

| 在应用里 | 实现方法 |
|---|---|
| 窗口从不等待网络 | 连接在[自己的线程](messages.md#work-that-takes-long)里运行，由 `oxy.send` 带来新内容 |
| 按 Enter 发送消息 | 输入框和按钮在一个[表单](components/form.md)里 |
| 列表停在最新的消息 | 它是一个[日志](components/log.md)组件 |
| 下次打开时名字还在 | [设置](desktop.md)保存了它 |
| 有一个测试像真人一样加入并聊天 | [`oxy.native.check`](testing.md) 使用真实的窗口和真实的服务器 |

服务器是一个没有窗口的小程序。一个循环处理所有用户，三条 SQL 语句保存消息。

> [!WARNING]
> 这个例子适合在你信任的网络里使用。聊天没有密码，本身也不加密。

## 你的应用

你也用 Oxy 做了应用吗？[提交一个 issue](https://github.com/mysbryce/oxy/issues/new/choose)，附上链接和图片，它也可以出现在这里。
