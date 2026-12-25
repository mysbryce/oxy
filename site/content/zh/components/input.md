# Input

单行文字的输入框。

![一个带占位文字的空输入框，以及一个有文字的](pictures/input.png)

[code]

文字由应用保存。每按一个键，`onChange` 就收到新的文字，之后输入框显示 `value` 里的内容。所以 `update` 也可以修改它，例如去掉空格：

[code]

## 带名称

每个输入框都需要名称，因为占位文字在输入第一个字母后就消失了。[表单项](field.md)在上方显示名称，`ariaLabel` 只给屏幕阅读器用。

![名称下面的输入框](pictures/input-field.png)

[code]

## 停用

![一个无法更改的输入框](pictures/input-off.png)

[code]

## 其他类型

| 类型 | 说明 |
|---|---|
| `text` | 就是本页这种，不写类型时也是它 |
| `number` | 数字输入框。[数字输入组件](number-input.md)还带按钮 |
| `checkbox` | [复选框](checkbox.md)，加上 `role: "switch"` 就是[开关](switch.md) |
| `radio` | [单选按钮组](radio-group.md)里的一个按钮 |
| `range` | [滑块](slider.md) |

目前还没有多行文本框，要等 Blood 先支持（[blood#2249](https://github.com/anomalyco/blood/issues/2249)）。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 里面的文字 |
| `onChange` | 收到新的文字。没有它，输入框只显示文字 |
| `placeholder` | 为空时显示的浅色文字 |
| `ariaLabel` | 给屏幕阅读器用的名称，用于没有其他名称的情况 |
| `variant` | `danger` 画出红色边框 |
| `disabled` | 停用它 |

## 外观

[code]
