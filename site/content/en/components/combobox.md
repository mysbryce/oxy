# Combobox

A [select](select.md) with a search field, for a long list.

![An open list with a search field above it](pictures/combobox.png)

```blood
o.combobox(s.font, s.query, [
    o.option("Fira Code"),
    o.option("Inter"),
    o.option("JetBrains Mono"),
    o.option("Noto Sans"),
], Msg.Query).onChange(Msg.Font)
```

The app keeps two texts: `s.font` is the chosen option, and `s.query` what somebody types into the search. Oxy leaves out the options that do not have that text in them. Empty the search when something is chosen, so that the list is whole again the next time:

```blood
fn update(mut s: State, move msg: Msg) {
    match move msg {
        .Font(font) => {
            s.font = move font
            s.query = ""
        }
        .Query(text) => s.query = move text
        _ => {}
    }
}
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the chosen option, or `""` |
| `query` | the text in the search |
| `options` | the whole list, one `option` each |
| `onQuery` | the message for the search |
| `placeholder` | what it shows while nothing is chosen: `Choose` |
| `none` | what it says when nothing fits: `Nothing found` |
| `onChange` | gets the `value` of the next option |

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens it, and the search has the keyboard |
| Tab | goes from the search to the options |
| Escape | closes it |

## Its look

| Part | What it is |
|---|---|
| `button[variant=outline]` | the closed one |
| `.oxy-popover` | the panel |
| `.oxy-command`, `.oxy-options` | the search with the list, and the list |
