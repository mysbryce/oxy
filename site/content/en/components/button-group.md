# Button group

Joins buttons that belong together into one piece.

![A save button with a menu next to it](pictures/button-group.png)

```blood
o.button_group(.{}, [
    o.button("Save").onClick(.Save),
    o.menu(o.button("", .{ size: "icon", ariaLabel: "More" }).child(o.i("chevron.down")), [
        o.button("Save a copy").onClick(.Copy),
        o.button("Save as").onClick(.Open),
    ]),
])
```

## One of several

With a `value`, the group shows which button is the chosen one, and `onChange` gets the next one. Without lines between them, a [toggle group](toggle-group.md) does the same.

![Year, month and day in one piece, and month is chosen](pictures/button-group-value.png)

```blood
o.button_group(.{ value: s.period.clone() }, [
    o.button("Year", .{ value: "year", variant: "outline" }),
    o.button("Month", .{ value: "month", variant: "outline" }),
    o.button("Day", .{ value: "day", variant: "outline" }),
]).onChange(Msg.Period)
```

## With a field

A text, an [input](input.md), a [select](select.md) and a [menu](menu.md) can be in it too. A group with a field is as wide as the space it has.

![A text, a field and a button in one piece](pictures/button-group-field.png)

```blood
o.button_group(.{}, [
    o.span("Find"),
    o.input(.{ value: s.search.clone(), placeholder: "A name" }).onChange(Msg.Search),
    o.button("Go", .{ variant: "secondary" }).onClick(.Open),
])
```

## Below each other

![A plus above a minus](pictures/button-group-vertical.png)

```blood
o.button_group(.{ orientation: "vertical" }, [
    o.button("", .{ size: "icon", variant: "outline", ariaLabel: "Larger" })
        .child(o.i("plus")).onClick(.Open),
    o.button("", .{ size: "icon", variant: "outline", ariaLabel: "Smaller" })
        .child(o.i("minus")).onClick(.Close),
])
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the chosen button |
| `onChange` | gets the `value` of the next one |
| `orientation` | `vertical` puts the buttons below each other |
| `variant` | `outline` draws a line around the group and between the buttons. The group takes the variant of its first button when you leave it out |
| `size` | `small` or `large`, for everything in it |
| `disabled` | turns everything in it off |

## Its look

```css
.oxy-button-group > button:checked { background: rebeccapurple }
.oxy-button-group > span { background: #1b1430 }
```
