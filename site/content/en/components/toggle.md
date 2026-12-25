# Toggle

A button that stays pressed until somebody presses it again, such as bold in a text editor.

![A toggle that is on, and one that is off](pictures/toggle.png)

```blood
o.toggle("Bold", .{ checked: s.bold }).onClick(.Bold)
o.toggle("Italic", .{ checked: s.italic }).onClick(.Italic)
```

The app keeps the state. In `update`, turn it around:

```blood
fn update(mut s: State, move msg: Msg) {
    match move msg {
        .Bold => s.bold = !s.bold
        _ => {}
    }
}
```

For a setting that is on or off, a [switch](switch.md) says more, because people see both sides of it.

## What it takes

| Name | What it does |
|---|---|
| `text` | the words on it, and the first argument |
| `checked` | whether it is pressed |
| `onClick` | the message for each press |
| `size` | `small`, `large` or `icon`, as in a [button](button.md) |
| `disabled` | turns it off |

## Its look

```css
.oxy-toggle:checked { background: rebeccapurple; border-color: plum }
```
