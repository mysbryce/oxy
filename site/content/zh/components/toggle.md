# Toggle

按下后保持按下状态、再按一次才弹起的按钮，例如文本编辑器里的加粗。

![一个按下的切换按钮，以及一个未按下的](pictures/toggle.png)

[code]

状态由应用保存。在 `update` 里把它反过来：

[code]

对于开或关的设置，[开关](switch.md)表达得更清楚，因为人们能看到两种状态。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `text` | 按钮上的文字，也是第一个参数 |
| `checked` | 是否按下 |
| `onClick` | 每次按下发送的消息 |
| `size` | `small`、`large` 或 `icon`，和[按钮](button.md)一样 |
| `disabled` | 停用它 |

## 外观

[code]
