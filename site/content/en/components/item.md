# Item

One thing in a list, or one setting: two lines of text, and what belongs to it at the end.

![Two settings with a label and a button at the end](pictures/item.png)

```blood
o.item("Backup", "Every night at two", [o.badge("On")])
o.item("Password", "Changed in May", [
    o.button("Change", .{ variant: "secondary", size: "small" }).onClick(.Edit),
])
```

## A list of them

![Two people with their letters at the end](pictures/item-list.png)

```blood
let people: Vec<oxy.native.Element<Msg>> = []
for (letters, name) in [("AL", "Ada Lovelace"), ("GH", "Grace Hopper")] {
    people.push(o.item(name, "Can write", [o.avatar(letters)], .{ key: letters.clone() }))
}
o.div(.{ gap: 6.0 }, move people)
```

When the list can change, give each item a `key`, as in React, so that the window knows which one is which.

## What it takes

| Name | What it does |
|---|---|
| `title` | the first line |
| `text` | the second line, or `""` |
| `children` | what is at the end |
| `onClick` | makes the whole item a button for the mouse |

## Its look

| Part | What it is |
|---|---|
| `.oxy-item` | the box |
| `.oxy-item > .oxy-lines` | the two lines |
| `.oxy-title` | the first of them |
