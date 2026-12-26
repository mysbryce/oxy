# Checkbox

让人回答是或否。点击它的文字也可以。

![一个勾选的复选框，以及一个未勾选的](pictures/checkbox.png)

[code]

## 带说明

最后一个参数是第二行文字，`variant: "card"` 给两行一起加上边框。

![两个带第二行文字的复选框，其中一个有边框](pictures/checkbox-card.png)

[code]

## 禁用

![一个无法更改的复选框](pictures/checkbox-off.png)

[code]

## 不带文字

在表格里，这一行本身已经说明了内容。`input` 只是那个方框，它需要 `ariaLabel`：

![只有方框](pictures/checkbox-alone.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `text` | 旁边的文字，也是第一个参数 |
| `checked` | 是否勾选 |
| `onClick` | 每次点击发送的消息。在 `update` 里把值反过来 |
| `variant` | `card` 给它加上边框 |
| `help` | 第二行文字，也是最后一个参数 |
| `disabled` | 禁用它 |

## 键盘

| 按键 | 作用 |
|---|---|
| Space, Enter | 勾选或取消勾选 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-choice` | 方框和它的文字，也可以加 `:checked` |
| `input[type=checkbox]` | 方框，也可以加 `:checked` |
