# Date picker

A button with a day on it that opens a [calendar](calendar.md).

![An open calendar below a button](pictures/date-picker.png)

```blood
o.date_picker(s.day, s.month, Msg.Month).onChange(Msg.Day)
```

It takes the same two texts as a calendar: the chosen day, and the month that shows. A click on a day closes it.

## In a form

![A name above a date picker without a day](pictures/date-picker-field.png)

```blood
let birthday = o.date_picker("", s.month, Msg.Month, "Choose your birthday")
    .onChange(Msg.Day)
o.field("Birthday", birthday)
```

The day shows as `2026-12-24`, which is the same in every country. For another form, make a [popover](popover.md) with a calendar in it, and write what you like on its button.

## What it takes

| Name | What it does |
|---|---|
| `day` | the chosen day as `"2026-12-24"`, or `""` |
| `month` | the month that shows, as `"2026-12"` |
| `onMonth` | the message for another month |
| `placeholder` | what it shows without a day: `Choose a day` |
| `words` | the names in another language, as for a [calendar](calendar.md) |
| `onChange` | gets another day |

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens it, and chooses the day |
| Tab | goes through the days |
| Escape | closes it |

## Its look

`.oxy-days` is the panel, and the rest is the same as in a [calendar](calendar.md):

```css
.oxy-days { background: #1b1430; border-radius: 16px }
```
