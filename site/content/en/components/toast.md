# Toast

A short message in the corner of the window, which leaves the rest of it usable.

![Two messages in the corner of a window](pictures/toast.png)

```blood
o.toasts([
    o.toast("Saved", "notes.txt"),
    o.toast("Deleted", "plan.pdf", .{}, [
        o.button("Undo", .{ variant: "ghost", size: "small" }).onClick(.Undo),
    ]),
])
```

`toasts` is the corner, and it shows nothing while it is empty. Make its children from a list in the state, and give each a `key`.

## Make it go away

`oxy.send_after` sends a message later, and `update` then takes the toast out of the state again:

```blood
fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys } {
    match move msg {
        .Save => {
            s.messages = s.messages + 1
            oxy.send_after(4000, Msg.Close)
        }
        .Close => if s.messages > 0 { s.messages = s.messages - 1 }
        _ => {}
    }
}
```

A toast is easy to miss. For something that people must read, use an [alert](alert.md), and when nobody looks at the window, a notification from the [desktop features](../desktop.md).

## What it takes

| Name | What it does |
|---|---|
| `title` | the first line |
| `text` | the second one, or `""` |
| `children` | what is at the end, such as a button |

## Its look

| Part | What it is |
|---|---|
| `.oxy-toasts` | the corner |
| `.oxy-toast` | one message |
