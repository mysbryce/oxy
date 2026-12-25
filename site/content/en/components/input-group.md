# Input group

One border around a field and what belongs to it, such as a symbol, a unit or a button.

![A search field with a symbol, and an address with its start](pictures/input-group.png)

```blood
let search = o.input(.{ value: s.search.clone(), placeholder: "Search" })
    .onChange(Msg.Search)
let address = o.input(.{ value: s.address.clone(), ariaLabel: "Address" })
    .onChange(Msg.Address)
o.input_group(.{}, [o.i("magnifyingglass"), search, o.kbd("Ctrl+K")])
o.input_group(.{}, [o.addon(.{}, [o.span("https://")]), address])
```

Write the parts in the order that people see them. An `addon` has its own background, and it is for one of the two ends.

## With a button or a menu

![A field with a button at its end, and one with a menu](pictures/input-group-button.png)

```blood
let email = o.input(.{ value: s.email.clone(), ariaLabel: "Email" })
    .onChange(Msg.Email)
let file = o.input(.{ value: s.name.clone(), ariaLabel: "File" })
    .onChange(Msg.Name)
o.input_group(.{}, [email, o.button("Send").onClick(.Share)])
o.input_group(.{}, [
    file,
    o.menu(o.button("", .{ size: "icon", variant: "ghost", ariaLabel: "More" })
        .child(o.i("ellipsis")), [o.button("Copy").onClick(.Copy)]),
])
```

## Sizes

![A small, a normal and a large group](pictures/input-group-size.png)

```blood
let small = o.input(.{ value: s.price.clone(), ariaLabel: "Price" }).onChange(Msg.Price)
let normal = o.input(.{ value: s.price.clone(), ariaLabel: "Price" }).onChange(Msg.Price)
let large = o.input(.{ value: s.price.clone(), ariaLabel: "Price" }).onChange(Msg.Price)
o.input_group(.{ size: "small" }, [o.span("€"), small, o.span("EUR")])
o.input_group(.{}, [o.span("€"), normal, o.span("EUR")])
o.input_group(.{ size: "large" }, [o.span("€"), large, o.span("EUR")])
```

## What it takes

| Name | What it does |
|---|---|
| `size` | `small` or `large` |
| `variant` | `danger` draws a red border. A [field](field.md) with a mistake sets it |
| `disabled` | turns everything in it off |

It can have an [input](input.md), a [select](select.md), a [button](button.md), a [menu](menu.md), a `span`, a [key](kbd.md), a [symbol](symbol.md) and an `addon` in it.

## Its look

| Part | What it is |
|---|---|
| `.oxy-input-group` | the border and what is in it |
| `.oxy-addon` | an end with its own background |
| `.oxy-input-group > button` | a button in it |
