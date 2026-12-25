# Tooltip

A few words about an element, while the mouse is on it.

![A dark label above a button](pictures/tooltip.png)

```blood
o.button("", .{ size: "icon", ariaLabel: "Refresh", title: "Load the list again" })
    .child(o.i("arrow.clockwise"))
    .onClick(.Open)
```

It is the prop `title`, as in HTML, and it works on every element, also on a text or a row of a table.

People without a mouse never see it. So use it for something that helps, and not for something that they must know. A button with only a symbol also needs an `ariaLabel`, which is what a screen reader says.

## What it takes

| Name | What it does |
|---|---|
| `title` | the words |

For more than a line, use a [hover card](hover-card.md).

## Its look

```css
.oxy-tooltip { background: rebeccapurple; font-size: 13px }
```
