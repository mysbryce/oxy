# Progress

How far something is. When nobody knows how long it takes, use a [spinner](spinner.md).

![A bar that is full to sixty percent](pictures/progress.png)

```blood
o.progress(.{ value: "60", ariaLabel: "Upload" })
```

`value` is a number as text. It goes from 0 to 100, unless `min` and `max` say something else.

## With words

![A file with its size and a bar below it](pictures/progress-words.png)

```blood
o.div(.{ gap: 8.0 }, [
    o.div(.{ flexDirection: "row", justifyContent: "space-between" }, [
        o.span("photo.png"),
        o.span("6 of 10 MB", .{ color: "var(--text-muted)" }),
    ]),
    o.progress(.{ value: "6", max: 10.0, ariaLabel: "photo.png" }),
])
```

A task in another thread sends how far it is with `oxy.send`, as in [State and messages](../messages.md).

## What it takes

| Name | What it does |
|---|---|
| `value` | how far it is, as text |
| `min`, `max` | the two ends: 0 and 100 when you leave them out |
| `ariaLabel` | what it is about, for a screen reader |

## Its look

The full part has the text color:

```css
progress { height: 10px; border-radius: 5px; color: plum }
```
