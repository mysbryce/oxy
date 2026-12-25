# Number input

A field for a number, with a button on each side that makes it smaller or larger.

![A number between a minus and a plus](pictures/number-input.png)

```blood
o.number_input(.{ value: s.count.clone(), min: 1.0, max: 9.0, ariaLabel: "People" })
    .onChange(Msg.Count)
```

`onChange` gets the number as text, such as `"3"`. The buttons stop at `min` and `max`. What somebody types can be outside of them, or be an empty text, so check it in `update` before you count with it:

```blood
let people = std.text.parse_u64(s.count) ?? 1
o.p("A table for $people")
```

## Steps

![A weight that moves by a half](pictures/number-input-step.png)

```blood
let weight = o.number_input(.{ value: s.weight.clone(), min: 0.0, step: 0.5 })
    .onChange(Msg.Weight)
o.field("Weight in kg", weight)
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the number, as text |
| `onChange` | gets the new number, as text |
| `min`, `max` | where the buttons stop. Without them, they go on |
| `step` | how far a button goes. It is 1 when you leave it out |
| `size`, `variant`, `disabled` | the same as for an [input group](input-group.md) |

Give `value`, `min`, `max`, `step`, `placeholder` and `ariaLabel` in the props and not after them, because the buttons and the field are made from them.

## Keyboard

| Key | What it does |
|---|---|
| Up, Down | one step more, or one less |

## Its look

It is an [input group](input-group.md) with the class `.oxy-number`:

```css
.oxy-number { width: 140px }
.oxy-number > input { text-align: center }
```
