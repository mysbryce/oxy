# Empty

What a list shows when it has nothing in it: why, and how to add the first thing.

![A symbol, two lines and a button](pictures/empty.png)

```blood
o.empty("folder", "No files yet", "They show here when you add some.", [
    o.button("Add a file").onClick(.Open),
])
```

## Instead of a list

```blood
if s.found.len() == 0 {
    o.empty("magnifyingglass", "Nothing found", "Try another word.")
} else {
    o.p("${s.found.len()} files have this word.")
}
```

## What it takes

| Name | What it does |
|---|---|
| `icon` | the name of a [symbol](symbol.md) |
| `title` | the first line |
| `text` | the second one |
| `children` | what comes below, usually a button |

## Its look

```css
.oxy-empty { padding: 64px }
.oxy-empty > i { color: plum }
```
