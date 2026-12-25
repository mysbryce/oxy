# Switch

A setting that is on or off, and works at once.

![A switch that is on, and one that is off](pictures/switch.png)

```blood
o.toggle_switch("Sync", .{ checked: s.sync }).onClick(.Sync)
o.toggle_switch("Dark mode", .{ checked: s.dark }).onClick(.Dark)
```

The function is called `toggle_switch`. When people have to press Save first, use a [checkbox](checkbox.md).

## With help

![A switch with a second line, inside a border](pictures/switch-card.png)

```blood
o.toggle_switch("Sync", .{ checked: s.sync, variant: "card" }, "Every hour")
    .onClick(.Sync)
```

## On the right

In a list of settings, the switch is often at the end of the line. A [field](field.md) does that:

![A setting with its switch on the right](pictures/switch-field.png)

```blood
o.field(
    "Sync",
    o.input(.{ type: "checkbox", role: "switch", checked: s.sync }).onClick(.Sync),
    "Every hour",
    "",
    .{ orientation: "horizontal" },
)
```

## What it takes

| Name | What it does |
|---|---|
| `text` | the words next to it, and the first argument |
| `checked` | whether it is on |
| `onClick` | the message for each click |
| `variant` | `card` puts a border around it |
| `help` | a second line, and the last argument |
| `disabled` | turns it off |

## Keyboard

| Key | What it does |
|---|---|
| Space, Enter | turns it on or off |

## Its look

```css
input[role=switch] { width: 46px }
input[role=switch]:checked { background: rebeccapurple; border-color: plum }
```
