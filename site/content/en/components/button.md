# Button

Runs something when people click it, or press Enter or Space on it.

![Buttons in the six variants](pictures/button.png)

```blood
o.button("Save").onClick(.Save)
o.button("Cancel", .{ variant: "secondary" }).onClick(.Cancel)
o.button("Open", .{ variant: "outline" }).onClick(.Open)
o.button("Skip", .{ variant: "ghost" }).onClick(.Close)
o.button("Delete", .{ variant: "danger" }).onClick(.Delete)
o.button("Read more", .{ variant: "link" }).onClick(.More)
```

The one without a variant stands out most, so use it once in each place, for what people came to do.

## Sizes

![A small, a normal and a large button](pictures/button-size.png)

```blood
o.button("Small", .{ size: "small" }).onClick(.Save)
o.button("Normal").onClick(.Save)
o.button("Large", .{ size: "large" }).onClick(.Save)
```

## With a symbol

![Buttons with a symbol after the text, before it, and alone](pictures/button-symbol.png)

```blood
o.button("Share").child(o.i("square.and.arrow.up")).onClick(.Share)
o.button("", .{ variant: "secondary" })
    .child(o.i("folder"))
    .child(o.span("Open"))
    .onClick(.Open)
o.button("", .{ size: "icon", variant: "outline", ariaLabel: "Settings" })
    .child(o.i("gearshape"))
    .onClick(.More)
```

Children come after the button's own text. To put a symbol first, leave that text empty and add the words as a `span`. A button with only a symbol needs an `ariaLabel`, because a screen reader has nothing else to say.

## Off or busy

![A button that is off, and one with a spinner](pictures/button-off.png)

```blood
o.button("Save", .{ disabled: true }).onClick(.Save)
o.button("Saving", .{ variant: "secondary", disabled: true })
    .child(o.spinner())
    .onClick(.Save)
```

## What it takes

| Name | What it does |
|---|---|
| `text` | the words on it, and the first argument |
| `onClick` | the message for `update`. Without one, nobody can press the button, unless it is in a [form](form.md) |
| `variant` | `secondary`, `outline`, `ghost`, `danger` or `link` |
| `size` | `small`, `large`, or `icon` for a square one |
| `disabled` | `true` makes it pale, and it takes no clicks and no keys |
| `title` | a [tooltip](tooltip.md) |
| `value` | what an `onChange` around it gets, as in a [toggle group](toggle-group.md) |

## Its look

A variant is only a name that a style file asks for, so an app can have more of them:

```css
button { border-radius: 10px }
button[variant=brand] { background: rebeccapurple }
button[variant=brand]:hover { background: slateblue }
```
