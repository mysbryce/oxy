# Toggle group

一组按钮，其中总有一个处于按下状态，例如左、中、右。

![左、中、右，左被选中](pictures/toggle-group.png)

[code]

整组只需要一条消息。它收到被按下按钮的 `value`，所以这里的 `Side` 是 `Side(str)`。

## 使用符号

![三个符号，第一个被选中](pictures/toggle-group-symbol.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 按下的按钮的 `value` |
| `onChange` | 收到新按下的按钮的 `value` |
| `disabled` | 禁用整组。写在某个 `toggle` 上时，只禁用那一个 |

## 外观

`.oxy-toggle-group` 是这一排，`.oxy-toggle` 是里面的每个按钮：

[code]
