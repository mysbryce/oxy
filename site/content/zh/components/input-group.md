# Input group

用一个边框把输入框和它的附属内容（例如符号、单位或按钮）围在一起。

![带符号的搜索框，以及带开头部分的网址](pictures/input-group.png)

[code]

各部分按显示的顺序写。`addon` 有自己的背景，放在两端中的一端。

## 带按钮或菜单

![末尾带按钮的输入框，以及带菜单的输入框](pictures/input-group-button.png)

[code]

## 尺寸

![小号、普通和大号的输入组](pictures/input-group-size.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `size` | `small` 或 `large` |
| `variant` | `danger` 画出红色边框。有错误的[表单项](field.md)会设置它 |
| `disabled` | 禁用里面的一切 |

里面可以放[输入框](input.md)、[选择框](select.md)、[按钮](button.md)、[菜单](menu.md)、`span`、[按键](kbd.md)、[符号](symbol.md)和 `addon`。

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-input-group` | 边框和里面的内容 |
| `.oxy-addon` | 有自己背景的一端 |
| `.oxy-input-group > button` | 里面的按钮 |
