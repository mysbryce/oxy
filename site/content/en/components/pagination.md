# Pagination

The numbers of the pages of a long list.

![Page four of twelve](pictures/pagination.png)

```blood
o.pagination(s.current, 12).onChange(Msg.Current)
```

The first argument is the open page, which starts at 1, and the second one is how many there are. `onChange` gets the next one as text:

```blood
fn update(mut s: State, move msg: Msg) {
    match move msg {
        .Current(page) => s.current = std.text.parse_u64(page) ?? 1
        _ => {}
    }
}
```

Of many pages, only the first, the last and those next to the open one show.

## Below a table

![A small table with the pages below it](pictures/pagination-table.png)

```blood
o.table(.{}, [
    o.tr(.{}, [o.th("Name"), o.th("Size")]),
    o.tr(.{}, [o.td("notes.txt"), o.td("4 KB")]),
    o.tr(.{}, [o.td("plan.pdf"), o.td("820 KB")]),
])
o.footer(.{}, [o.pagination(1, 3).onChange(Msg.Current)])
```

## What it takes

| Name | What it does |
|---|---|
| `page` | the number of the open page |
| `count` | how many pages there are |
| `onChange` | gets the number of the next one, as text |

## Its look

```css
.oxy-pagination button { border-radius: 17px }
.oxy-pagination button:checked { background: rebeccapurple }
```
