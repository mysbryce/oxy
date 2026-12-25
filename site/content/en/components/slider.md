# Slider

A number that people choose by moving a knob, when the exact value does not matter much.

![A slider at forty of a hundred](pictures/slider.png)

```blood
let volume = o.input(.{ type: "range", value: s.volume.clone() }).onChange(Msg.Volume)
o.field("Volume: ${s.volume}", volume)
```

It is an `input` with `type: "range"`, as in HTML. `onChange` gets the number as text, also while the knob moves.

## Steps

![A slider from zero to one](pictures/slider-step.png)

```blood
let light = o.input(.{
    type: "range",
    value: s.light.clone(),
    min: 0.0,
    max: 1.0,
    step: 0.1,
}).onChange(Msg.Light)
o.field("Light: ${s.light}", light)
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the number, as text |
| `onChange` | gets the new number, as text |
| `min`, `max` | the two ends: 0 and 100 when you leave them out |
| `step` | how far it moves at once: 1 when you leave it out |
| `ariaLabel` | its name for a screen reader, when it is not in a [field](field.md) |
| `disabled` | turns it off |

## Keyboard

| Key | What it does |
|---|---|
| Right, Up | one step more |
| Left, Down | one step less |
| Home, End | the smallest and the largest value |

## Its look

The knob and the full part have the text color, and the rest of the line the background:

```css
input[type=range] { color: plum; background: #1b1430 }
```
