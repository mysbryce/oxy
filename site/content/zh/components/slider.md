# Slider

通过移动滑钮选择数字，适合精确值不太重要的情况。

![停在 40 处的滑块，最大值是 100](pictures/slider.png)

[code]

它是 `type: "range"` 的 `input`，和 HTML 一样。`onChange` 以字符串形式收到数字，滑钮移动过程中也会收到。

## 步长

![从零到一的滑块](pictures/slider-step.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 字符串形式的数字 |
| `onChange` | 以字符串形式收到新数字 |
| `min`, `max` | 两端的值：不写时是 0 和 100 |
| `step` | 每次移动多少：不写时是 1 |
| `ariaLabel` | 给屏幕阅读器用的名称，用于不在[表单项](field.md)里的情况 |
| `disabled` | 禁用它 |

## 键盘

| 按键 | 作用 |
|---|---|
| Right, Up | 增加一步 |
| Left, Down | 减少一步 |
| Home, End | 最小值和最大值 |

## 外观

滑钮和已填充的部分使用文字颜色，线的其余部分使用背景色：

[code]
