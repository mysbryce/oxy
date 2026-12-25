# Resizable

Two parts with a line between them that people can move.

![A list and a page with a line between them](pictures/resizable.png)

```blood
let files = o.div(.{ padding: 14.0 }, [o.span("notes.txt"), o.span("plan.pdf")])
let page = o.div(.{ padding: 14.0 }, [o.h3("Notes"), o.p("Buy milk.")])
o.resizable(files.width(160.0).minWidth(120.0), page, .{ height: 140.0 })
```

The first part starts with its own `width`. Its `minWidth` and `maxWidth` hold while people move the line, and so does the `minWidth` of the second one.

## Below each other

![A page above a line, and the messages below it](pictures/resizable-vertical.png)

```blood
let page = o.div(.{ padding: 14.0 }, [o.h3("main.blood"), o.p("No mistakes.")])
let messages = o.div(.{ padding: 14.0 }, [o.code("ok: check")])
o.resizable(page.height(90.0), messages, .{ orientation: "vertical", height: 160.0 })
```

## Keep the size

The window remembers the size until it closes. For the next start, `onChange` gets it in points, as text, when the mouse lets go. Save it with [settings](../desktop.md), and give it back as the `width`.

## What it takes

| Name | What it does |
|---|---|
| `first`, `second` | the two parts |
| `orientation` | `vertical` puts them below each other. The size is then a `height` |
| `onChange` | gets the new size of the first part, as text |
| `ariaLabel` | the name of the line for a screen reader |

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes to the line |
| Arrow keys | move it by 16 points |

## Its look

```css
.oxy-handle { background: slateblue }
.oxy-handle:hover { background: plum }
```
