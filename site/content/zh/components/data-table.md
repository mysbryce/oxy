# Data table

点击表头可以排序的[表格](table.md)。

![三个文件，按名称排序](pictures/data-table.png)

[code]

表格自己不做任何排序。`onChange` 收到被点击表头的 `key`，例如 `name`；最大的排在前面时是 `-name`，然后应用给各行排序。当各行来自数据库、这里只有其中几行时，这样做同样可行。

## 可以选择的行

`checked` 标记一行。在第一列放不带文字的[复选框](checkbox.md)，就可以选择多行：

![每一行都有复选框的表格](pictures/data-table-choose.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `columns` | 每列一个 `title`，然后是 `key`、`width` 和 `textAlign`。只有带 `key` 的列才能排序 |
| `rows` | 每行一个 `o.tr`，每列对应一个 `o.td` |
| `value` | 当前排序用的 `key`，前面加 `-` 表示反方向 |
| `onChange` | 收到下一个排序方式 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-data-table` | 表格 |
| `.oxy-sort` | 可以排序的表头，也可以加 `:checked` |
| `tr:checked` | 选中的行 |
