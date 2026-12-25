# Log

A list that grows at its end, such as the messages of a chat or the output of a program. It stays at the newest line.

![A box with the last lines of a longer list](pictures/log.png)

```blood
let lines: Vec<oxy.native.Element<Msg>> = []
for text in s.said { lines.push(o.p(text)) }
let box = oxy.native.Props { role: "log", ariaLabel: "Output", overflow: "auto", height: 170.0, gap: 4.0, padding: 14.0, background: "var(--raised)" }
o.div(move box, move lines)
```

A log is a `div` with `role: "log"` that scrolls. When a new line comes, it scrolls down to it. When somebody has scrolled back to read, it stays where it is, until they return to the end.

It needs two things: `overflow: "auto"`, and a height. To fill the rest of the window, use `flexGrow: 1.0` in place of `height`.

## Long lists

The window draws all lines, also those that nobody sees. So remove the oldest ones in `update` before there are too many:

```blood state/state.blood
.Line(text) => {
    s.said.push(move text)
    if s.said.len() > 1000 { let _ = try s.said.remove(0) }
}
```

Lines that come from another thread, such as a connection, arrive with [`oxy.send`](../messages.md#work-that-takes-long).

## What it takes

| Name | What it does |
|---|---|
| `role: "log"` | stays at the end |
| `ariaLabel` | its name for a screen reader |

## Its look

A log has no look of its own. In a style file, it is `[role=log]`.
