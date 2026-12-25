# Menu

A button that opens a list of things to do.

![An open menu with keys and a line](pictures/menu.png)

```blood
o.menu(o.button("File", .{ variant: "outline" }).child(o.i("chevron.down")), [
    o.button("New").child(o.kbd("Ctrl+N")).onClick(.New),
    o.button("Open").child(o.kbd("Ctrl+O")).onClick(.Open),
    o.hr(),
    o.button("Delete").onClick(.Delete),
])
```

The first argument is what opens it, and the second one has its lines. It opens and closes by itself, so the app needs no message for that. An `hr` separates the lines, and a `span` is a title for the ones below it.

## One message for all lines

With an `onChange` on the menu, it gets the `value` of the line that somebody chooses. `checked` marks a line.

![A menu with a title and a chosen line](pictures/menu-value.png)

```blood
o.menu(o.button("Sort", .{ variant: "outline" }), [
    o.span("Sort by"),
    o.button("Name", .{ value: "name", checked: s.order == "name" }),
    o.button("Size", .{ value: "size", checked: s.order == "size" }),
    o.button("Date", .{ value: "date", checked: s.order == "date" }),
]).onChange(Msg.Order)
```

## Other menus

| For | Use |
|---|---|
| a click with the right mouse button | a [context menu](context-menu.md) |
| File, Edit and View in a row | a [menubar](menubar.md), or the system's own menu from the [desktop features](../desktop.md) |
| anything else than lines | a [popover](popover.md) |

## What it takes

| Name | What it does |
|---|---|
| `control` | the button that opens it |
| `items` | its lines: `button`, `hr` and `span` |
| `onChange` | gets the `value` of a line |
| `disabled` | on a line, turns it off |

Props after it, such as `.width(260.0)`, are for the panel.

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens it, and chooses a line |
| Up, Down, Home, End | go through the lines |
| Escape | closes it |

## Its look

`.oxy-menu` is the panel, also of a [select](select.md):

```css
.oxy-menu { width: 240px; background: #1b1430 }
.oxy-menu button:hover { background: rebeccapurple }
```
