# Button group

把相关的按钮连成一体。

![保存按钮和它旁边的菜单](pictures/button-group.png)

[code]

## 多选一

有了 `value`，按钮组会显示选中的是哪个按钮，`onChange` 会收到新选中按钮的 `value`。如果按钮之间不要分隔线，[切换按钮组](toggle-group.md)能做同样的事。

![年、月、日连成一体，月被选中](pictures/button-group-value.png)

[code]

## 带输入框

里面还可以放文字、[输入框](input.md)、[选择框](select.md)和[菜单](menu.md)。带输入框的按钮组会占满可用的宽度。

![连成一体的文字、输入框和按钮](pictures/button-group-field.png)

[code]

## 上下排列

![加号在减号上面](pictures/button-group-vertical.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 选中按钮的 `value` |
| `onChange` | 收到新选中按钮的 `value` |
| `orientation` | `vertical` 让按钮上下排列 |
| `variant` | `outline` 会在整组周围和按钮之间画线。不写时，用第一个按钮的变体 |
| `size` | `small` 或 `large`，作用于里面的一切 |
| `disabled` | 禁用里面的一切 |

## 外观

[code]
