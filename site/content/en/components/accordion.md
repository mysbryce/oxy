# Accordion

Titles that show their text when people click them. Only one of them is open at a time.

![Three questions, and the first one is open](pictures/accordion.png)

```blood
o.accordion("questions", [
    o.details(.{ open: true }, [
        o.summary("Does it work without a network?"),
        o.p("Yes. Everything is on your computer."),
    ]),
    o.details(.{}, [
        o.summary("Can I move my files?"),
        o.p("Yes, to any folder."),
    ]),
    o.details(.{}, [
        o.summary("Does it cost anything?"),
        o.p("No."),
    ]),
])
```

The first argument is a name. Every accordion in a window needs its own. The window remembers what is open, so the app needs no message for it.

## Each on its own

Without an accordion, a `details` opens and closes by itself, and the others stay as they are.

![Two titles that are both open](pictures/accordion-details.png)

```blood
o.details(.{ open: true }, [o.summary("Size"), o.p("4 KB")])
o.details(.{ open: true }, [o.summary("Folder"), o.p("Documents")])
```

## What it takes

| Name | What it does |
|---|---|
| `name` | the first argument of an `accordion` |
| `open` | whether a `details` is open at the start |

The first child of a `details` is its `summary`, and any elements can follow.

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes to the next title |
| Space, Enter | opens or closes it |

## Its look

```css
summary { padding: 14px 0; font-weight: bold }
details { border-color: var(--divider); border-width: 1px; padding: 0 14px }
```
