# 更新和链接

## 让应用自己更新

安装好的应用可以下载下一个版本，确认它来自你，然后替换自己。文件可以放在任何 Web 服务器上，也可以放在 GitHub Releases 里。

1. 运行一次 `oxy key`。它会生成给版本签名的密钥，并显示要写进 `oxy.json` 的两行：文件的地址和公钥。
2. 在 `package.blood` 里添加 `oxy.update` 的 `Dep`，写法和 `oxy.desktop` 的相同。
3. 在状态和消息里给更新留出位置：

[code]

`UPDATES` 由 `oxy build` 写出，`oxy.update.UpdateSys` 由 `main` 提供。

> [!WARNING]
> 请备份密钥。如果丢了，用户手里的应用就再也无法更新。

| 消息 | 作用 |
|---|---|
| `.Update(.Check)` | 检查有没有新版本 |
| `.Update(.Install)` | 安装新版本，并重新打开应用 |

`s.updates.step` 说明该显示什么：`Checking`、`Newest`、`Ready`、`Loading` 或 `Failed`。如果想在每次启动时检查，就在 `main` 里的 `run` 之前调用 `oxy.send(Msg.Update(.Check))`。

每次发布新版本时，提高 `package.blood` 里的 `version`，在每个系统上运行 `oxy build`，再把安装程序和 `update-*.json` 文件放到那个地址。在 Linux 上，应用必须是用 `.deb` 安装的，更新时系统会要求输入密码。

## 从链接打开应用

在 `oxy.json` 里写上 `"links": "my-app"`，安装后的应用就能打开 `my-app://open?id=5` 这样的链接。在 `main` 里的 `run` 之前调用下面的函数，`update` 就会以消息的形式收到每个链接：

[code]

如果应用已经打开，它同样会收到链接，不会再启动第二个。任何网站都能做出这样的链接，所以使用之前要检查其中的内容。
