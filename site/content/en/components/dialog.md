# Dialog

A small window in front of the app's own one, for something that has to be done first.

![A dialog with a field and two buttons](pictures/dialog.png)

```blood
o.dialog(.{ open: s.renames, ariaLabel: "Rename the file" }, [
    o.header(.{}, [o.h2("Rename the file"), o.p("Links to it still work.")]),
    o.input(.{ value: s.name.clone(), ariaLabel: "Name" }).onChange(Msg.Name),
    o.footer(.{}, [
        o.button("Cancel", .{ variant: "ghost" }).onClick(.Cancel),
        o.button("Rename").onClick(.Save),
    ]),
]).onClose(.Cancel)
```

It can be anywhere in the tree, because it always shows in the middle of the window. The app opens it by setting `open`. `onClose` is for the Escape key and for a click next to the dialog, so `Cancel` has to make `open` false again:

```blood
fn update(mut s: State, move msg: Msg) {
    match move msg {
        .Edit => s.renames = true
        .Cancel => s.renames = false
        _ => {}
    }
}
```

When it opens, its first control gets the keyboard. The controls behind it get nothing until it closes.

| For | Use |
|---|---|
| a question with yes and no | an [alert dialog](alert-dialog.md) |
| something long, such as settings | a [drawer](drawer.md) |
| a file or a folder | the system's own dialogs, from the [desktop features](../desktop.md) |

## What it takes

| Name | What it does |
|---|---|
| `open` | whether it shows |
| `onClose` | the message for the Escape key and a click next to it. Without it, only your buttons close the dialog |
| `ariaLabel` | its name for a screen reader |
| `width` | 420 when you leave it out |

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes through the controls in it |
| Escape | sends `onClose` |

## Its look

```css
dialog { width: 520px; background: #1b1430; border-radius: 20px }
```
