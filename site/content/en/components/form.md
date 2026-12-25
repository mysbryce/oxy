# Form

Several fields that belong together. Enter in a text field sends the form.

![Two fields, and below them the buttons Cancel and Save](pictures/form.png)

```blood
o.form(.{}, [
    o.field("Name", o.input(.{ value: s.name.clone() }).onChange(Msg.Name)),
    o.field("Email", o.input(.{ value: s.email.clone() }).onChange(Msg.Email)),
    o.footer(.{}, [
        o.button("Cancel").variant("secondary").onClick(.Cancel),
        o.button("Save"),
    ]),
]).onSubmit(.Save)
```

`Save` has no message of its own, so it sends the one of the form. `Cancel` has one, so it sends that. The words that somebody wrote are already in your state, because each `onChange` has put them there. So `Save` carries nothing, and `update` decides what happens:

```blood state/state.blood
.Save => if s.name.trim() == "" { s.problem = "Please write a name." } else { save(s) }
```

## One field

A form does not need to look like one. This is how a chat sends a message with Enter:

![A field for a message, with the button Send next to it](pictures/form-one.png)

```blood
o.form(.{ flexDirection: "row", gap: 8.0 }, [
    o.input(.{ value: s.query.clone(), placeholder: "Message" }).onChange(Msg.Query),
    o.button("Send"),
]).onSubmit(.Save)
```

To empty the field after that, set its text to `""` in `update`.

## What it takes

| Name | What it does |
|---|---|
| `onSubmit` | the message for Enter, and for a button without a message |
| `type: "button"` | on a button in the form: it does nothing with the form |
| `flexDirection` | `row` puts everything next to each other |

## Keys

| Key | What it does |
|---|---|
| Enter in a text field | sends the form, unless the button that sends it is disabled |
| Enter or Space on a button | presses the button |

## Its look

A `form` has no look, except for a gap of 12 points between the parts. In a style file, its name is `form`.
