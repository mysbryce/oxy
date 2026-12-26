# Alert dialog

一个必须先回答才能继续其他操作的问题。

![带两个按钮的问题](pictures/alert-dialog.png)

[code]

点击对话框外部不会关闭它，所以不会有人误答。把安全的按钮写在前面，因为第一个按钮会获得键盘焦点。按钮上要写清楚会发生什么：“Delete it” 比 “Yes” 清楚。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `title` | 问题 |
| `text` | 之后会发生什么 |
| `open` | 是否显示 |
| `children` | 按钮，安全的那个放在前面 |
| `onClose` | Escape 键发送的消息 |

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 移到下一个按钮 |
| Escape | 发送 `onClose` |

## 外观

[code]
