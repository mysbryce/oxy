# Radio group

A few answers of which people choose one. They see all of them at once.

![Three sizes, and medium is chosen](pictures/radio-group.png)

```blood
o.radio_group(.{ value: s.size.clone() }, [
    o.radio("small", "Small"),
    o.radio("medium", "Medium"),
    o.radio("large", "Large"),
]).onChange(Msg.Size)
```

For more than about five answers, a [select](select.md) needs less space.

## As cards

![Two plans with a border and a second line](pictures/radio-group-card.png)

```blood
o.radio_group(.{ value: s.plan.clone() }, [
    o.radio("free", "Free", .{ variant: "card" }, "For one person"),
    o.radio("team", "Team", .{ variant: "card" }, "For up to ten people"),
]).onChange(Msg.Plan)
```

## In a row

![Three answers next to each other](pictures/radio-group-row.png)

```blood
o.radio_group(.{ value: s.size.clone(), flexDirection: "row", gap: 20.0 }, [
    o.radio("small", "Small"),
    o.radio("medium", "Medium"),
    o.radio("large", "Large"),
]).onChange(Msg.Size)
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the chosen `radio` |
| `onChange` | gets the `value` of the next one |
| `disabled` | turns the whole group off |

A `radio` takes its `value`, its words, and then `variant`, `disabled` and a second line, as a [checkbox](checkbox.md) does.

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes to the next answer |
| Space, Enter | chooses it |

## Its look

| Part | What it is |
|---|---|
| `.oxy-radio-group` | the whole list |
| `.oxy-choice` | an answer with its words, also with `:checked` |
| `input[type=radio]` | the circle |
