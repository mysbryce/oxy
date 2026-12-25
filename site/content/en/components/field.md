# Field

Puts a name above a control, and below it some help, or what is wrong.

![A field for a name, with help below it](pictures/field.png)

```blood
let name = o.input(.{ value: s.name.clone() }).onChange(Msg.Name)
o.field("Name", name, "Other people see it.")
```

The name is also what a screen reader says for the control, so the control needs no `ariaLabel`. It works with every control on these pages, also with a [group](input-group.md) or a [date picker](date-picker.md).

## Something is wrong

The fourth argument is the mistake. While it is empty, nothing shows. Otherwise it shows in red below the control. The border of an input, a select, an [input group](input-group.md) or a [number input](number-input.md) turns red too.

![A field with a red border, and a red text below it](pictures/field-error.png)

```blood
let wrong = if s.name.contains("@") { "" } else { "An address has an @ in it." }
let email = o.input(.{ value: s.name.clone() }).onChange(Msg.Name)
o.field("Email", email, "", wrong)
```

## The control on the right

![A setting with a switch on its right](pictures/field-horizontal.png)

```blood
o.field(
    "Sound",
    o.input(.{ type: "checkbox", role: "switch", checked: s.sync }).onClick(.Sync),
    "For new messages",
    "",
    .{ orientation: "horizontal" },
)
```

## What it takes

| Name | What it does |
|---|---|
| `label` | the name above the control |
| `control` | an [input](input.md), a [select](select.md) or any other control |
| `help` | a line below it, or `""` |
| `error` | what is wrong, or `""` |
| `orientation` | `horizontal` puts the control on the right |

## Its look

| Part | What it is |
|---|---|
| `.oxy-field` | the whole field |
| `.oxy-field .oxy-title` | its name |
| `.oxy-error` | what is wrong |
| `input[variant=danger]` | an input with a mistake |
