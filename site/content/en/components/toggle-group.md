# Toggle group

Buttons of which one is always pressed, such as left, center and right.

![Left, center and right, and left is chosen](pictures/toggle-group.png)

```blood
o.toggle_group(.{ value: s.side.clone() }, [
    o.toggle("Left", .{ value: "left" }),
    o.toggle("Center", .{ value: "center" }),
    o.toggle("Right", .{ value: "right" }),
]).onChange(Msg.Side)
```

One message is enough for the whole group. It gets the `value` of the button that somebody presses, so here `Side` is `Side(str)`.

## With symbols

![Three symbols, and the first is chosen](pictures/toggle-group-symbol.png)

```blood
o.toggle_group(.{ value: s.side.clone() }, [
    o.toggle("", .{ value: "left", size: "icon", ariaLabel: "List" })
        .child(o.i("line.3.horizontal")),
    o.toggle("", .{ value: "center", size: "icon", ariaLabel: "Text" })
        .child(o.i("text.alignleft")),
    o.toggle("", .{ value: "right", size: "icon", ariaLabel: "Two parts" })
        .child(o.i("rectangle.split.2x1.fill")),
]).onChange(Msg.Side)
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the pressed button |
| `onChange` | gets the `value` of the next one |
| `disabled` | turns the whole group off. On one `toggle`, it is only for that one |

## Its look

`.oxy-toggle-group` is the row, and `.oxy-toggle` each button in it:

```css
.oxy-toggle-group { gap: 0 }
.oxy-toggle-group > .oxy-toggle { border-radius: 0 }
```
