# Command

一个搜索框，下面列出应用能做的所有事情。

![搜索框和下面的三行](pictures/command.png)

[code]

Oxy 会略去不包含所搜文字的行。`onChange` 收到被选中那一行的 `value`。

## 在窗口前面

大多数应用用 Ctrl+K 之类的快捷键在[对话框](dialog.md)里打开它：

![对话框里的同一个列表](pictures/command-dialog.png)

[code]

快捷键来自[系统功能](../desktop.md)。要在表单里从很长的列表中选一个值，用[组合框](combobox.md)。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `query` | 搜索框里的文字 |
| `options` | 所有能找到的内容 |
| `onQuery` | 搜索框的消息 |
| `placeholder` | 搜索框为空时显示的文字：`Search` |
| `none` | 没有匹配项时显示的文字：`Nothing found` |
| `onChange` | 收到被选中行的 `value` |

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 从搜索框移到各行 |
| Enter, Space | 选择一行 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-command` | 搜索框连同列表 |
| `.oxy-options` | 列表 |
