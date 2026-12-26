# Calendar

显示一个月，用来选择其中的一天。

![2026 年 12 月，24 日被选中](pictures/calendar.png)

[code]

应用保存两个字符串：`s.day` 是选中的日期，例如 `"2026-12-24"`；`s.month` 是正在显示的月份，例如 `"2026-12"`。箭头发送 `Month`，点击某一天发送 `Day`。在表单里，[日期选择器](date-picker.md)占的地方更少。

## 换一种语言

`CalendarWords` 里有用逗号分隔的各个名称，以及一周从哪天开始，0 表示星期日：

![同一个月的西班牙语版本](pictures/calendar-words.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `day` | 选中的日期，如 `"2026-12-24"`，或 `""` |
| `month` | 正在显示的月份，如 `"2026-12"` |
| `onMonth` | 换月份时的消息 |
| `words` | 另一种语言的名称 |
| `onChange` | 收到新选中的日期 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-calendar` | 整个月 |
| `.oxy-month` | 带箭头的那一行 |
| `.oxy-week` | 一行日期 |
| `button.oxy-day`, `span.oxy-day` | 一天（也可以加 `:checked`），以及星期的名称 |
