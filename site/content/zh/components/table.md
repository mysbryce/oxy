# Table

行和列。要用表头给行排序，请用[数据表格](data-table.md)。

![三列的表格](pictures/table.png)

[code]

所有列一样宽。

## 列宽，以及文字以外的内容

单元格上的 `width` 只对那一个单元格有效，所以每一行都要写。文字为空的 `td` 可以放一个 `child`。

![有一个窄列、每行带一个标签的表格](pictures/table-width.png)

[code]

## 很长的表格

给一个框设置 `height` 和 `overflow: "auto"`，就可以滚动表格。如果有几百行，就在样式文件里加上 `tr { height: 36px; content-visibility: auto }`，Oxy 就只画窗口可见部分附近的行。如果有好几千行，用[分页](pagination.md)会更快。

## 外观

[code]
