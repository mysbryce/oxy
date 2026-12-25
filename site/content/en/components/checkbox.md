# Checkbox

Something that people say yes or no to. A click on its words works too.

![A checkbox that is on, and one that is off](pictures/checkbox.png)

```blood
o.checkbox("Save on exit", .{ checked: s.save }).onClick(.Save)
o.checkbox("Send me news", .{ checked: s.news }).onClick(.News)
```

## With help

The last argument is a second line, and `variant: "card"` puts a border around both.

![Two checkboxes with a second line, and one of them with a border](pictures/checkbox-card.png)

```blood
o.checkbox("Backup", .{ checked: s.save }, "Every night at two").onClick(.Save)
o.checkbox("Backup", .{ checked: s.save, variant: "card" }, "Every night at two")
    .onClick(.Save)
```

## Off

![A checkbox that nobody can change](pictures/checkbox-off.png)

```blood
o.checkbox("Backup", .{ checked: s.save, disabled: true }, "Only while the disk is there")
    .onClick(.Save)
```

## Without words

In a table, the row already says what it is about. An `input` is the box alone, and it needs an `ariaLabel`:

![Only the box](pictures/checkbox-alone.png)

```blood
o.input(.{ type: "checkbox", checked: s.save, ariaLabel: "Choose this row" }).onClick(.Save)
```

## What it takes

| Name | What it does |
|---|---|
| `text` | the words next to it, and the first argument |
| `checked` | whether it is on |
| `onClick` | the message for each click. In `update`, turn the value around |
| `variant` | `card` puts a border around it |
| `help` | a second line, and the last argument |
| `disabled` | turns it off |

## Keyboard

| Key | What it does |
|---|---|
| Space, Enter | turns it on or off |

## Its look

| Part | What it is |
|---|---|
| `.oxy-choice` | the box with its words, also with `:checked` |
| `input[type=checkbox]` | the box, also with `:checked` |
