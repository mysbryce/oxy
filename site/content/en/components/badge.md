# Badge

A word or a number next to something, such as its state.

![Badges in the four variants](pictures/badge.png)

```blood
o.badge("New")
o.badge("Draft", .{ variant: "secondary" })
o.badge("Beta", .{ variant: "outline" })
o.badge("Failed", .{ variant: "danger" })
```

## In other things

![A button with a number, and an item with a state](pictures/badge-in.png)

```blood
o.button("Messages", .{ variant: "outline" })
    .child(o.badge("3"))
    .onClick(.Open)
o.item("Upload", "photo.png", [o.badge("Failed", .{ variant: "danger" })])
```

A badge is not a button, and the keyboard cannot reach it. So use a [button](button.md) for something to press.

## What it takes

| Name | What it does |
|---|---|
| `text` | the words, and the first argument |
| `variant` | `secondary`, `outline` or `danger` |

## Its look

```css
.oxy-badge { border-radius: 4px }
.oxy-badge[variant=done] { background: seagreen }
```
