# Spinner

Turns while something takes a moment.

![A spinner, and one in a button](pictures/spinner.png)

```blood
o.spinner()
o.spinner(.{ width: 32.0, color: "var(--accent)" })
o.button("Saving", .{ disabled: true }).child(o.spinner()).onClick(.Save)
```

It is as large as the text around it, or as its `width`. For the place of something that is still loading, use a [skeleton](skeleton.md), and when you know how far it is, a [progress](progress.md).

## What it takes

| Name | What it does |
|---|---|
| `width` | how large it is |
| `color` | its color. It is the color of the text when you leave it out |

## Its look

```css
.oxy-spinner { color: plum }
```
