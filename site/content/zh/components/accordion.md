# Accordion

点击标题就显示它的文字。同一时间只有一个是打开的。

![三个问题，第一个是打开的](pictures/accordion.png)

[code]

第一个参数是名字。窗口里的每个手风琴都需要自己的名字。窗口会记住哪一项是打开的，所以应用不需要为此准备消息。

## 各自独立

不放进手风琴时，每个 `details` 各自打开和关闭，不影响其他的。

![两个都打开着的标题](pictures/accordion-details.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `name` | `accordion` 的第一个参数 |
| `open` | `details` 一开始是否打开 |

`details` 的第一个子元素是它的 `summary`，后面可以接任何元素。

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 移到下一个标题 |
| Space, Enter | 打开或关闭它 |

## 外观

[code]
