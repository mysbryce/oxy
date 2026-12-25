# Context menu

A menu that opens where somebody clicks with the right mouse button.

![A menu over a box](pictures/context-menu.png)

```blood
let area = o.div(.{
    height: 120.0,
    borderWidth: 1.0,
    borderColor: "var(--divider)",
    borderRadius: 8.0,
    justifyContent: "center",
    textAlign: "center",
}, [o.p("Click here with the right mouse button")])
o.context_menu(area, [
    o.button("Copy").child(o.kbd("Ctrl+C")).onClick(.Copy),
    o.button("Rename").onClick(.Edit),
    o.hr(),
    o.button("Delete").onClick(.Delete),
])
```

The first argument is the element that it belongs to, such as a row of a table or a whole page. The second one has its lines, which are the same as in a [menu](menu.md).

The keyboard does not reach it, and many people never try the right button. So whatever is in it must also be somewhere else, such as in a [menu](menu.md) or in the app's own menu.

## What it takes

| Name | What it does |
|---|---|
| `area` | the element that people click |
| `items` | its lines: `button`, `hr` and `span` |
| `onChange` | gets the `value` of a line |

## Its look

It is a `.oxy-menu`, as every [menu](menu.md). For one place, give it a class:

```css
.wide { width: 280px }
```
