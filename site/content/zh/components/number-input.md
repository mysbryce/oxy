# Number input

数字输入框，两侧各有一个按钮，用来减小或增大数字。

![减号和加号之间的数字](pictures/number-input.png)

[code]

`onChange` 以字符串形式收到数字，例如 `"3"`。按钮到 `min` 和 `max` 就停。手动输入的内容可能超出这个范围，也可能是空字符串，所以计算之前要在 `update` 里检查：

[code]

## 步长

![每次变化半个单位的体重](pictures/number-input-step.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 字符串形式的数字 |
| `onChange` | 以字符串形式收到新数字 |
| `min`, `max` | 按钮停下的位置。不写的话就没有限制 |
| `step` | 按一次按钮变化多少。不写时是 1 |
| `size`, `variant`, `disabled` | 和[输入组](input-group.md)相同 |

`value`、`min`、`max`、`step`、`placeholder` 和 `ariaLabel` 要写在属性里，不要接在后面，因为按钮和输入框是根据它们生成的。

## 键盘

| 按键 | 作用 |
|---|---|
| Up, Down | 增加一步，或减少一步 |

## 外观

它是一个带 `.oxy-number` 类的[输入组](input-group.md)：

[code]
