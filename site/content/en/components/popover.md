# Popover

Anything at all in a small panel next to a button.

![A panel with a switch and a slider](pictures/popover.png)

```blood
o.popover(o.button("View", .{ variant: "outline" }), [
    o.toggle_switch("Dark mode", .{ checked: s.dark }).onClick(.Dark),
    o.field(
        "Volume",
        o.input(.{ type: "range", value: s.volume.clone() }).onChange(Msg.Volume),
    ),
])
```

The first argument is what opens it. It closes with Escape, or with a click next to it, and the app needs no message for either. When there is no space below the button, the panel is above it.

A click on something in the panel does not close it. For a list of things to do, use a [menu](menu.md), and to show something while the mouse rests on a name, a [hover card](hover-card.md).

## What it takes

| Name | What it does |
|---|---|
| `control` | the button that opens it |
| `children` | what is in the panel |
| `props` | for the panel, such as `width`. It is 280 when you leave it out |

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens it, and its first control gets the keyboard |
| Tab | goes through the controls in it |
| Escape | closes it |

## Its look

```css
.oxy-popover { width: 340px; background: #1b1430 }
```
