# Data table

A [table](table.md) with titles that sort it.

![Three files, sorted by name](pictures/data-table.png)

```blood
o.data_table([
    .{ title: "Name", key: "name" },
    .{ title: "Size", key: "size", width: 110.0, textAlign: "right" },
], [
    o.tr(.{ key: "a", checked: true }, [o.td("notes.txt"), o.td("4 KB")]),
    o.tr(.{ key: "b" }, [o.td("photo.png"), o.td("2 MB")]),
    o.tr(.{ key: "c" }, [o.td("plan.pdf"), o.td("820 KB")]),
], .{ value: s.order.clone() }).onChange(Msg.Order)
```

The table does not sort anything itself. `onChange` gets the `key` of the title that somebody clicks, such as `name`, or `-name` when the largest one comes first, and the app then sorts its rows. That also works when the rows come from a database, and only a few of them are here.

## Rows that people choose

`checked` marks a row. A [checkbox](checkbox.md) without words in the first column lets people choose several:

![A table with a checkbox in each row](pictures/data-table-choose.png)

```blood
let one = o.input(.{ type: "checkbox", checked: s.save, ariaLabel: "notes.txt" })
let two = o.input(.{ type: "checkbox", checked: s.news, ariaLabel: "plan.pdf" })
o.data_table([
    .{ title: "", width: 44.0 },
    .{ title: "Name", key: "name" },
], [
    o.tr(.{ checked: s.save }, [o.td("").child(one.onClick(.Save)), o.td("notes.txt")]),
    o.tr(.{ checked: s.news }, [o.td("").child(two.onClick(.News)), o.td("plan.pdf")]),
], .{ value: s.order.clone() }).onChange(Msg.Order)
```

## What it takes

| Name | What it does |
|---|---|
| `columns` | a `title` for each, and then `key`, `width` and `textAlign`. Only a column with a `key` can sort |
| `rows` | an `o.tr` for each, with an `o.td` for each column |
| `value` | the `key` of the order now, with a `-` in front for the other direction |
| `onChange` | gets the next order |

## Its look

| Part | What it is |
|---|---|
| `.oxy-data-table` | the table |
| `.oxy-sort` | a title that sorts, also with `:checked` |
| `tr:checked` | a chosen row |
