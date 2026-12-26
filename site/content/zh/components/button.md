# Button

点击它，或者在它上面按 Enter 或 Space，就会执行某个操作。

![六种变体的按钮](pictures/button.png)

[code]

不写变体的按钮最显眼，所以每个地方只用一次，用在人们来这里要做的那件事上。

## 尺寸

![小号、普通和大号按钮](pictures/button-size.png)

[code]

## 带符号

![符号在文字后面、在文字前面和单独使用的按钮](pictures/button-symbol.png)

[code]

子元素排在按钮自己的文字后面。要让符号在前面，就把这段文字留空，再用 `span` 添加文字。只有符号的按钮需要 `ariaLabel`，因为屏幕阅读器没有别的可读。

## 禁用或忙碌

![一个禁用的按钮，以及一个带加载圈的按钮](pictures/button-off.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `text` | 按钮上的文字，也是第一个参数 |
| `onClick` | 发给 `update` 的消息。没有它，按钮就按不了，除非按钮在[表单](form.md)里 |
| `variant` | `secondary`、`outline`、`ghost`、`danger` 或 `link` |
| `size` | `small`、`large`，或者表示方形按钮的 `icon` |
| `disabled` | `true` 让它变淡，并且不响应点击和按键 |
| `title` | [工具提示](tooltip.md) |
| `value` | 外层的 `onChange` 收到的值，例如在[切换按钮组](toggle-group.md)里 |

## 外观

变体只是样式文件用来匹配的一个名字，所以应用可以有更多变体：

[code]
