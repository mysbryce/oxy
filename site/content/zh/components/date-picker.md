# Date picker

一个显示日期的按钮，点击后打开[日历](calendar.md)。

![按钮下面打开的日历](pictures/date-picker.png)

[code]

它接收的两个字符串和日历一样：选中的日期，以及正在显示的月份。点击某一天就会关闭。

## 在表单里

![名称下面是一个没有日期的日期选择器](pictures/date-picker-field.png)

[code]

日期显示为 `2026-12-24`，在每个国家都一样。要用别的格式，就做一个里面放日历的[弹出层](popover.md)，在它的按钮上写你想写的内容。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `day` | 选中的日期，如 `"2026-12-24"`，或 `""` |
| `month` | 正在显示的月份，如 `"2026-12"` |
| `onMonth` | 换月份时的消息 |
| `placeholder` | 没有日期时显示的文字：`Choose a day` |
| `words` | 另一种语言的名称，和[日历](calendar.md)一样 |
| `onChange` | 收到新选中的日期 |

## 键盘

| 按键 | 作用 |
|---|---|
| Enter, Space | 打开它，并选择日期 |
| Tab | 依次移过各个日期 |
| Escape | 关闭它 |

## 外观

`.oxy-days` 是面板，其余部分和[日历](calendar.md)一样：

[code]
