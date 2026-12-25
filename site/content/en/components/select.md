# Select

A list that opens, for one of many answers.

![An open list of sizes](pictures/select.png)

```blood
o.select(.{ value: s.size.clone() }, [
    o.option("Small", .{ value: "small" }),
    o.option("Medium", .{ value: "medium" }),
    o.option("Large", .{ value: "large" }),
]).onChange(Msg.Size)
```

`onChange` gets the `value` of the option. An option without one gives its text.

## Nothing chosen yet

While no option has the `value`, the select shows its `placeholder`.

![A select that asks for a country](pictures/select-placeholder.png)

```blood
let country = o.select(.{ value: s.country.clone(), placeholder: "Choose one" }, [
    o.option("Brazil", .{ value: "br" }),
    o.option("Japan", .{ value: "jp" }),
    o.option("Thailand", .{ value: "th" }),
]).onChange(Msg.Country)
o.field("Country", country)
```

## Groups

A `span` is a title for the options below it, and an `hr` is a line between them.

![A list with two titles and a line](pictures/select-group.png)

```blood
o.select(.{ value: s.size.clone(), placeholder: "Paper" }, [
    o.span("Europe"),
    o.option("A4", .{ value: "a4" }),
    o.option("A3", .{ value: "a3" }),
    o.hr(),
    o.span("America"),
    o.option("Letter", .{ value: "letter" }),
]).onChange(Msg.Size)
```

For a long list, a [combobox](combobox.md) has a search field.

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the chosen `option` |
| `onChange` | gets the next one |
| `placeholder` | what it shows while nothing is chosen |
| `disabled` | turns it off. On one `option`, it is only for that one |

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens the list, and chooses the option |
| Up, Down, Home, End | go through the options |
| Escape | closes the list |

## Its look

| Part | What it is |
|---|---|
| `select` | the closed one |
| `.oxy-menu` | the list. It is never narrower than the select |
| `option:checked` | the chosen option |
