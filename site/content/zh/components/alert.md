# Alert

人们在继续操作之前应该读一下的内容。它一直留在页面里。

![一条提示，以及一条带按钮的红色提示](pictures/alert.png)

[code]

会自己消失的消息，用[消息提示](toast.md)。需要马上回答的问题，用[警告对话框](alert-dialog.md)。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `title` | 第一行 |
| `text` | 第二行 |
| `variant` | `danger` 用于出错的情况，符号也不一样 |
| `children` | 文字后面的内容，例如一个按钮 |

## 外观

[code]

里面的 `.oxy-title` 是第一行。
