# Field

在控件上方显示名称，在下方显示说明或错误。

![一个名称输入项，下面有说明](pictures/field.png)

[code]

这个名称也是屏幕阅读器为控件读出的内容，所以控件不需要 `ariaLabel`。这些页面上的所有控件都能用它，[输入组](input-group.md)和[日期选择器](date-picker.md)也可以。

## 出错时

第四个参数是错误信息。它为空时什么都不显示，否则它以红色显示在控件下方。输入框、选择框、[输入组](input-group.md)和[数字输入组件](number-input.md)的边框也会变红。

![带红色边框的输入框，下面是红色文字](pictures/field-error.png)

[code]

## 控件在右边

![右边带开关的一项设置](pictures/field-horizontal.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `label` | 控件上方的名称 |
| `control` | [输入框](input.md)、[选择框](select.md)或其他任何控件 |
| `help` | 下面的一行文字，或 `""` |
| `error` | 错误信息，或 `""` |
| `orientation` | `horizontal` 把控件放在右边 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-field` | 整个组件 |
| `.oxy-field .oxy-title` | 它的名称 |
| `.oxy-error` | 错误信息 |
| `input[variant=danger]` | 有错误的输入框 |
