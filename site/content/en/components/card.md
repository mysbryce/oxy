# Card

A box around things that belong together.

![A card with a title, a text and two buttons](pictures/card.png)

```blood
o.card(.{}, [
    o.header(.{}, [o.h3("Invite somebody"), o.p("They can read, but not write.")]),
    o.input(.{ value: s.email.clone(), ariaLabel: "Email" }).onChange(Msg.Email),
    o.footer(.{}, [
        o.button("Cancel", .{ variant: "ghost" }).onClick(.Cancel),
        o.button("Invite").onClick(.Share),
    ]),
])
```

A `header` puts a title and its text close together, and a `footer` puts its buttons in a row on the right. Both are optional.

## Next to each other

![Three cards with a number each](pictures/card-row.png)

```blood
o.div(.{ flexDirection: "row" }, [
    o.card(.{ flexGrow: 1.0 }, [o.p("Files"), o.h1("128")]),
    o.card(.{ flexGrow: 1.0 }, [o.p("Folders"), o.h1("12")]),
    o.card(.{ flexGrow: 1.0 }, [o.p("Free"), o.h1("40 GB")]),
])
```

## A card that people click

With an `onClick`, the whole card is a button.

![A card with a border in another color](pictures/card-click.png)

```blood
o.card(.{ className: "plan", borderColor: "var(--accent)" }, [
    o.h3("Team"),
    o.p("For up to ten people."),
]).onClick(.Open)
```

The keyboard does not reach such a card, so put a [button](button.md) into it too.

## Its look

```css
.oxy-card { background: #1b1430; border-radius: 0; padding: 24px }
.plan:hover { background: var(--secondary) }
```
