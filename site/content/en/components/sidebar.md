# Sidebar

The pages of an app, one below the other, at the side of the window.

![A sidebar with four pages next to the open one](pictures/sidebar.png)

```blood
o.div(.{ flexDirection: "row", gap: 24.0 }, [
    o.sidebar(.{ value: s.page.clone() }, [
        o.sidebar_item("inbox", "Inbox", "tray"),
        o.sidebar_item("sent", "Sent", "paperplane"),
        o.sidebar_item("trash", "Trash", "trash"),
        o.sidebar_item("settings", "Settings", "gearshape"),
    ]).onChange(Msg.Page),
    o.div(.{ flexGrow: 1.0 }, [o.h2("Inbox"), o.p("Nothing new.")]),
])
```

An item takes its `value`, its words and the name of a [symbol](symbol.md).

## With titles

Any element can be in it, such as a small title above a group of pages.

![Two groups of pages with a title above each](pictures/sidebar-group.png)

```blood
o.sidebar(.{ value: s.page.clone() }, [
    o.span("Mail", .{ color: "var(--text-muted)", fontSize: 12.0 }),
    o.sidebar_item("inbox", "Inbox", "tray"),
    o.sidebar_item("sent", "Sent", "paperplane"),
    o.span("App", .{ color: "var(--text-muted)", fontSize: 12.0 }),
    o.sidebar_item("settings", "Settings", "gearshape"),
]).onChange(Msg.Page)
```

To let people choose how wide it is, put it into a [resizable](resizable.md).

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the open page |
| `onChange` | gets the `value` of the next one |

## Its look

```css
.oxy-sidebar { width: 240px; padding: 12px; background: #0a0a14 }
.oxy-sidebar button:checked { background: rebeccapurple }
```
