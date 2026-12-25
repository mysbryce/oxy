# Input

A field for one line of text.

![An empty field with a placeholder, and one with a text](pictures/input.png)

```blood
o.input(.{ value: s.search.clone(), placeholder: "Search" }).onChange(Msg.Search)
o.input(.{ value: s.name.clone(), ariaLabel: "Name" }).onChange(Msg.Name)
```

The app keeps the text. `onChange` gets the new one after each key, and the field shows what is in `value` after that. So `update` can also change it, such as to leave out spaces:

```blood
fn update(mut s: State, move msg: Msg) {
    match move msg {
        .Name(text) => s.name = text.replace(" ", "")
        _ => {}
    }
}
```

## With a name

Every field needs a name, because the placeholder is gone after the first letter. A [field](field.md) shows one above it, and `ariaLabel` is only for a screen reader.

![A name above a field](pictures/input-field.png)

```blood
let name = o.input(.{ value: s.name.clone() }).onChange(Msg.Name)
o.field("Name", name)
```

## Off

![A field that nobody can change](pictures/input-off.png)

```blood
o.input(.{ value: s.name.clone(), disabled: true }).onChange(Msg.Name)
```

## Other types

| Type | What it is |
|---|---|
| `text` | this one, also when you write no type |
| `number` | a field for a number. The [number input](number-input.md) has buttons too |
| `checkbox` | a [checkbox](checkbox.md), or a [switch](switch.md) with `role: "switch"` |
| `radio` | one button of a [radio group](radio-group.md) |
| `range` | a [slider](slider.md) |

There is no field with several lines yet. It has to come from Blood first ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).

## What it takes

| Name | What it does |
|---|---|
| `value` | the text in it |
| `onChange` | gets the new text. Without it, the field only shows the text |
| `placeholder` | a pale text while it is empty |
| `ariaLabel` | its name for a screen reader, when it has no other one |
| `variant` | `danger` draws a red border |
| `disabled` | turns it off |

## Its look

```css
input { background: #0a0a14; border-color: slateblue }
```
