# Calendar

One month, to choose a day in.

![December 2026, and the 24th is chosen](pictures/calendar.png)

```blood
o.calendar(s.day, s.month, Msg.Month).onChange(Msg.Day)
```

The app keeps two texts: `s.day` is the chosen day, such as `"2026-12-24"`, and `s.month` the month that shows, such as `"2026-12"`. The arrows send `Month`, and a click on a day sends `Day`. In a form, a [date picker](date-picker.md) needs less space.

## In another language

`CalendarWords` has the names, separated by commas, and the day that a week starts with, where 0 is Sunday:

![The same month in Spanish](pictures/calendar-words.png)

```blood
let spanish = oxy.native.CalendarWords {
    months: "enero,febrero,marzo,abril,mayo,junio,julio,agosto,septiembre,octubre,noviembre,diciembre",
    days: "do,lu,ma,mi,ju,vi,sá",
    first: 1,
}
o.calendar(s.day, s.month, Msg.Month, spanish).onChange(Msg.Day)
```

## What it takes

| Name | What it does |
|---|---|
| `day` | the chosen day as `"2026-12-24"`, or `""` |
| `month` | the month that shows, as `"2026-12"` |
| `onMonth` | the message for another month |
| `words` | the names in another language |
| `onChange` | gets another day |

## Its look

| Part | What it is |
|---|---|
| `.oxy-calendar` | the whole month |
| `.oxy-month` | the line with the arrows |
| `.oxy-week` | a row of days |
| `button.oxy-day`, `span.oxy-day` | a day, also with `:checked`, and the name of one |
