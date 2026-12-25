# Separator

A line between two things, also with a word in it.

![A line, and one with the word or](pictures/separator.png)

```blood
o.hr()
o.separator("or")
```

## In a row

Between things in a row, an `hr` goes down:

![Two texts with a line between them](pictures/separator-row.png)

```blood
o.div(.{ flexDirection: "row", alignItems: "center" }, [
    o.span("4 KB"),
    o.hr(),
    o.span("Changed today"),
])
```

## Its look

| Part | What it is |
|---|---|
| `hr` | the line. Its `height` is how thick it is |
| `.oxy-separator` | the word with its two lines |

```css
hr { background: slateblue; height: 2px }
```
