# Table

Rows and columns. For titles that sort the rows, there is the [data table](data-table.md).

![A table with three columns](pictures/table.png)

```blood
o.table(.{}, [
    o.tr(.{}, [o.th("Name"), o.th("Kind"), o.th("Size")]),
    o.tr(.{}, [o.td("notes.txt"), o.td("Text"), o.td("4 KB")]),
    o.tr(.{}, [o.td("plan.pdf"), o.td("PDF"), o.td("820 KB")]),
])
```

All columns are equally wide.

## Widths, and more than text

A `width` on a cell is for that cell only, so write it in every row. A `td` with an empty text can have a `child`.

![A table with a narrow column and a label in each row](pictures/table-width.png)

```blood
o.table(.{}, [
    o.tr(.{}, [o.th("Name"), o.th("State").width(110.0)]),
    o.tr(.{}, [o.td("Backup"), o.td("").width(110.0).child(o.badge("On"))]),
    o.tr(.{}, [
        o.td("Sync"),
        o.td("").width(110.0).child(o.badge("Off", .{ variant: "secondary" })),
    ]),
])
```

## A long table

A box with a `height` and `overflow: "auto"` lets people scroll it. With hundreds of rows, add `tr { height: 36px; content-visibility: auto }` to your style file, and Oxy draws only those near what the window shows. For many thousands, a [pagination](pagination.md) is quicker.

## Its look

```css
tr:first-child { background: #1b1430 }
td { padding: 6px 12px }
table { border-width: 0 }
```
