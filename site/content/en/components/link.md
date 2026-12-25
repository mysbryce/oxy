# Link

Looks like a link on the web. What it does is up to you.

![A blue text](pictures/link.png)

```blood
o.a("Read the guide").onClick(.More)
```

## Open a page

`oxy.desktop.open_link` opens a website in the person's browser. It is one of the [desktop features](../desktop.md).

For a page of the app itself, the message changes the state, as with a [sidebar](sidebar.md). Next to other buttons, a [button](button.md) with `variant: "link"` looks the same and is as high as the others.

## What it takes

| Name | What it does |
|---|---|
| `text` | the words, and the first argument |
| `onClick` | the message for a click, Enter or Space |
| `title` | a [tooltip](tooltip.md), such as the address |

## Its look

```css
a { color: plum }
a:hover { color: white }
```
