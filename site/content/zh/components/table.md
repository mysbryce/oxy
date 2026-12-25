# Table

行和列。要用表头给行排序，有[数据表格](data-table.md)。

![三列的表格](pictures/table.png)

[code]

所有列一样宽。

## 列宽，以及文字以外的内容

单元格上的 `width` 只对那一个单元格有效，所以每一行都要写。文字为空的 `td` 可以放一个 `child`。

![有一个窄列、每行带一个标签的表格](pictures/table-width.png)

[code]

## 很长的表格

给一个框设置 `height` 和 `overflow: "auto"`，就可以滚动表格。Oxy 会绘制每一行，包括看不到的行，所以最多显示几百行，并加上[分页](pagination.md)。

## 外观

[code]
