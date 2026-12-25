# Drawer

A panel that slides in from an edge of the window, for things that need more space than a [dialog](dialog.md).

![A panel at the right edge of the window](pictures/drawer.png)

```blood
o.drawer(.{ open: s.settings, ariaLabel: "Settings" }, [
    o.header(.{}, [o.h2("Settings"), o.p("For this computer")]),
    o.div(.{ flexGrow: 1.0, overflow: "auto" }, [
        o.toggle_switch("Sync", .{ checked: s.sync }).onClick(.Sync),
        o.toggle_switch("Dark mode", .{ checked: s.dark }).onClick(.Dark),
    ]),
    o.footer(.{}, [o.button("Done").onClick(.Close)]),
]).onClose(.Close)
```

The part with `flexGrow` and `overflow` takes the space between the title and the buttons, and people can scroll it.

## From another side

![A panel at the lower edge of the window](pictures/drawer-bottom.png)

```blood
o.drawer(.{ open: s.settings, side: "bottom", ariaLabel: "Share" }, [
    o.header(.{}, [o.h2("Share"), o.p("Everybody with the link can read it.")]),
    o.footer(.{}, [o.button("Copy the link").onClick(.Copy)]),
]).onClose(.Close)
```

## What it takes

| Name | What it does |
|---|---|
| `open` | whether it shows |
| `side` | `left`, `right`, `top` or `bottom`. It is `right` when you leave it out |
| `size` | `small` or `large`, for the sides `left` and `right`. Or give it a `width` |
| `onClose` | the message for the Escape key and a click next to it |
| `ariaLabel` | its name for a screen reader |

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes through the controls in it |
| Escape | sends `onClose` |

## Its look

```css
.oxy-drawer { background: #1b1430 }
.oxy-drawer[side=right] { width: 460px; border-radius: 24px 0 0 24px }
```
