# Switch

一个开或关的设置，切换后立即生效。

![一个打开的开关，以及一个关闭的](pictures/switch.png)

[code]

这个函数叫 `toggle_switch`。如果需要先按保存才生效，用[复选框](checkbox.md)。

## 带说明

![带第二行文字、有边框的开关](pictures/switch-card.png)

[code]

## 放在右边

在设置列表里，开关常常放在行尾。[表单项](field.md)可以做到：

![开关在右边的一项设置](pictures/switch-field.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `text` | 旁边的文字，也是第一个参数 |
| `checked` | 是否打开 |
| `onClick` | 每次点击发送的消息 |
| `variant` | `card` 给它加上边框 |
| `help` | 第二行文字，也是最后一个参数 |
| `disabled` | 停用它 |

## 键盘

| 按键 | 作用 |
|---|---|
| Space, Enter | 打开或关闭它 |

## 外观

[code]
