# Alert dialog

A question that needs an answer before anything else happens.

![A question with two buttons](pictures/alert-dialog.png)

```blood
o.alert_dialog("Delete the file?", "Nobody can bring it back.", .{ open: s.asks }, [
    o.button("Keep it", .{ variant: "secondary" }).onClick(.Cancel),
    o.button("Delete it", .{ variant: "danger" }).onClick(.Delete),
]).onClose(.Cancel)
```

A click next to it does not close it, so nobody answers by accident. Write the safe button first, because the first one gets the keyboard. And say on the buttons what happens: "Delete it" is clearer than "Yes".

## What it takes

| Name | What it does |
|---|---|
| `title` | the question |
| `text` | what happens then |
| `open` | whether it shows |
| `children` | the buttons, with the safe one first |
| `onClose` | the message for the Escape key |

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes to the next button |
| Escape | sends `onClose` |

## Its look

```css
.oxy-alert-dialog { width: 360px; border-color: var(--danger) }
```
