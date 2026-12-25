# Pagination

长列表的页码。

![共十二页中的第四页](pictures/pagination.png)

[code]

第一个参数是当前页，从 1 开始；第二个参数是总页数。`onChange` 以文字形式收到下一个页码：

[code]

页数很多时，只显示第一页、最后一页和当前页旁边的几页。

## 放在表格下面

![一个小表格，下面是页码](pictures/pagination-table.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `page` | 当前页的页码 |
| `count` | 总页数 |
| `onChange` | 以文字形式收到下一个页码 |

## 外观

[code]
