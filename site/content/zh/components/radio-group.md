# Radio group

几个答案，从中选一个。所有答案同时显示。

![三种尺寸，中号被选中](pictures/radio-group.png)

[code]

答案超过大约五个时，[选择框](select.md)占的地方更少。

## 做成卡片

![两个带边框和第二行文字的套餐](pictures/radio-group-card.png)

[code]

## 排成一行

![并排的三个答案](pictures/radio-group-row.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 选中的 `radio` 的 `value` |
| `onChange` | 收到下一个的 `value` |
| `disabled` | 停用整组 |

`radio` 接收它的 `value` 和文字，然后是 `variant`、`disabled` 和第二行文字，和[复选框](checkbox.md)一样。

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 移到下一个答案 |
| Space, Enter | 选择它 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-radio-group` | 整个列表 |
| `.oxy-choice` | 一个答案和它的文字，也可以加 `:checked` |
| `input[type=radio]` | 圆圈 |
