# Hover card

More about something, while the mouse rests on it.

![A small card below a name](pictures/hover-card.png)

```blood
o.hover_card(o.a("@ada").onClick(.Profile), [
    o.div(.{ flexDirection: "row", alignItems: "center" }, [
        o.avatar("AL", .{ size: "large" }),
        o.div(.{ gap: 2.0, flexGrow: 1.0 }, [
            o.h3("Ada Lovelace"),
            o.p("Wrote the first program."),
        ]),
    ]),
])
```

It comes when the mouse has rested on the name for 0.3 seconds, and stays while the mouse is on the card, so people can click a link in it.

The keyboard does not reach it. So put only things on it that people also see after a click on the name. For a few words, a [tooltip](tooltip.md) is enough.

## What it takes

| Name | What it does |
|---|---|
| `control` | the element that the mouse rests on |
| `children` | what is on the card |
| `props` | for the card, such as `width` |

## Its look

The card is a `.oxy-popover`. For another look, give it a class of its own:

```css
.person { width: 320px; background: #1b1430 }
```
