# Combobox

带搜索框的[选择框](select.md)，适合很长的列表。

![打开的列表，上面有搜索框](pictures/combobox.png)

[code]

应用保存两个字符串：`s.font` 是选中的选项，`s.query` 是用户在搜索框里输入的内容。Oxy 会略去不包含这段文字的选项。选中某项后要清空搜索框，下次打开时列表才是完整的：

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 选中选项的 `value`，或 `""` |
| `query` | 搜索框里的文字 |
| `options` | 整个列表，每项一个 `option` |
| `onQuery` | 搜索框的消息 |
| `placeholder` | 什么都没选时显示的文字：`Choose` |
| `none` | 没有匹配项时显示的文字：`Nothing found` |
| `onChange` | 收到新选中选项的 `value` |

## 键盘

| 按键 | 作用 |
|---|---|
| Enter, Space | 打开它，键盘焦点在搜索框 |
| Tab | 从搜索框移到选项 |
| Escape | 关闭它 |

## 外观

| 部分 | 说明 |
|---|---|
| `button[variant=outline]` | 关闭时的样子 |
| `.oxy-popover` | 面板 |
| `.oxy-command`, `.oxy-options` | 搜索框连同列表，以及列表 |
