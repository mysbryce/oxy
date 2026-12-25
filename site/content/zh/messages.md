# 状态和消息

无论用哪种前端，Oxy 应用都由三部分组成。**状态**是一个结构体，保存应用知道的一切。**消息**说明发生了什么。`update` 接收状态和一条消息，然后修改状态。

[code]

每处理完一条消息，窗口就会显示新的状态。你不需要自己去改窗口。

## 从初始状态开始

`run` 接收应用的初始状态。如果想把内容留到下次启动，就在 `update` 里保存，在 `main` 里读取：

[code]

## 从自己的代码发送消息

| 调用 | 作用 |
|---|---|
| `oxy.send(Msg.Start)` | 在当前消息之后发送 |
| `oxy.send_after(1000, Msg.Tick)` | 一秒后发送 |

启动时要做的事，在 `main` 里的 `run` 之前调用 `oxy.send`。要做时钟，只需在每次收到 `Tick` 时给自己发送下一个。

## 耗时的工作

`update` 运行期间，窗口不会有反应。所以下载、连接或较长的计算需要自己的线程。`fork` 启动一个线程，`oxy.send` 把结果带回来，因为任何线程都可以调用它：

[code]

`orders` 是通往另一个线程的通道，`Order` 是你自己的枚举。`update` 用 `orders.try_send(.Load("notes.txt"))` 把工作放进去，然后立刻返回。线程一个一个地取出来，并说明得到了什么：

[code]

`recv` 等待下一项工作。窗口关闭后，`main` 会关闭通道。这时 `recv` 失败，线程就结束了。

[案例展示里的聊天应用](showcase.md)就是这样保持连接的。在 0.7.14 之前，只有窗口自己线程里的代码才能调用 `oxy.send`。

## 一个应用，两种前端

`oxy.native.run` 和 `oxy.webview.run` 接收相同的窗口、状态和 `update`，只有最后一部分不同：要么是 `view` 和样式，要么是网页。所以同一个应用可以两种都有，例如 [examples/counter](https://github.com/mysbryce/oxy/tree/main/examples/counter)。
