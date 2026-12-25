# Link

看起来像网页上的链接。点击后做什么由你决定。

![一段蓝色文字](pictures/link.png)

[code]

## 打开网页

`oxy.desktop.open_link` 在用户的浏览器里打开网站。它是[系统功能](../desktop.md)之一。

要去应用自己的某个页面，就让消息修改状态，和[侧边栏](sidebar.md)一样。和其他按钮放在一起时，`variant: "link"` 的[按钮](button.md)看起来一样，高度也和其他按钮相同。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `text` | 文字，也是第一个参数 |
| `onClick` | 点击、按 Enter 或 Space 时发送的消息 |
| `title` | [提示文字](tooltip.md)，例如网址 |

## 外观

[code]
