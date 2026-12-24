# Components

Native apps have about 40 components. They work with the keyboard and a screen reader, and they look good without any style of your own.

## Buttons

![Buttons, toggles and a menu](pictures/actions.png)

```blood
o.button("Save").onClick(.Save)
o.button("Delete", .{ variant: "danger", size: "small" }).onClick(.Delete)
o.button("Open", .{ variant: "outline" }).child(o.i("folder.fill")).onClick(.Open)
o.toggle_group(.{ value: s.side.clone() }, [
    o.toggle("Left", .{ value: "left" }),
    o.toggle("Right", .{ value: "right" }),
]).onChange(Msg.Side)
```

The variants are `secondary`, `outline`, `ghost`, `danger` and `link`. `button_group` joins several.

## Forms

![A form with a calendar and a slider](pictures/forms.png)

```blood
let name = o.input(.{ value: s.name.clone() }).onChange(Msg.Name)
o.field("Name", name, "Other people see it.")

o.select(.{ value: s.size.clone() }, [
    o.option("Small", .{ value: "s" }),
    o.option("Large", .{ value: "l" }),
]).onChange(Msg.Size)

o.combobox(s.country, s.query, countries, Msg.Query).onChange(Msg.Country)
o.radio_group(.{ value: s.size.clone() }, [
    o.radio("s", "Small"),
    o.radio("l", "Large"),
]).onChange(Msg.Size)
o.date_picker(s.day, s.month, Msg.Month).onChange(Msg.Day)
```

An `input` can be a text field, a `checkbox`, a switch (`role: "switch"`) or a slider (`type: "range"`). `field` puts a name above a control, and help or a mistake below it.

An element with an `onChange` gets the `value` of whatever somebody clicks in it. So a list, a group of radio buttons, tabs or a menu need only one message.

## Content

![Tabs, a table, messages and a card](pictures/content.png)

```blood
o.tabs(.{ value: s.tab.clone() }, [
    o.tab("all", "All"),
    o.tab("done", "Done"),
]).onChange(Msg.Tab)

o.card(.{}, [
    o.item("Backup", "Every night", [o.badge("On")]),
    o.progress(.{ value: "60" }),
])

o.table(.{}, [o.tr(.{}, [o.th("Name")]), o.tr(.{}, [o.td("Ann")])])
o.alert("No connection", "Your changes are saved here for now.")
```

Also here: `sidebar`, `breadcrumb`, `pagination`, `accordion`, `avatar`, `empty`, `spinner`, `skeleton`, `hr` and `kbd`.

## In front of the window

![A dialog in front of the window](pictures/windows.png)

```blood
o.dialog(.{ open: s.asks, ariaLabel: "Delete the file?" }, [
    o.h2("Delete the file?"),
    o.button("Delete", .{ variant: "danger" }).onClick(.Delete),
]).onClose(.Cancel)

o.menu(o.button("File"), [
    o.button("Open", .{ value: "open" }),
    o.button("Close", .{ value: "close" }),
]).onChange(Msg.Menu)

o.popover(o.button("More"), [o.p("Anything can be in here.")])
o.toasts([o.toast("Saved", "The file is in your folder.")])
```

Menus and popovers open and close by themselves. Escape closes them, and the arrow keys move in a menu. `o.hover_card` takes the same two things as `o.popover`, and shows the second while the mouse rests on the first. The keyboard does not reach it, so people must find what is in it somewhere else too. `side: "right"` puts a dialog at that side. `title: "text"` on any element is its tooltip.

## All of them

| For | Components |
|---|---|
| Buttons | `button`, `button_group`, `toggle`, `toggle_group` |
| Forms | `field`, `input`, `input_group`, `select`, `combobox`, `radio_group`, `calendar`, `date_picker` |
| Pages | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details` |
| Content | `card`, `item`, `table`, `badge`, `avatar`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `kbd`, `code`, `a`, `i` |
| In front of the window | `dialog`, `menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` shows a symbol, and `command` is a search field with a list of actions.

## Change how they look

Each component has a class that starts with `oxy-`. A `.style` file can change it, and add variants of your own:

```css
.oxy-card { background: #1b1430; border-radius: 0 }
button[variant=brand] { background: rebeccapurple }
```

## Symbols

`o.i("star")` draws a symbol, and `.child(o.i("star"))` puts one into a button. These names work:

```text
arrow.clockwise  arrow.counterclockwise  arrow.down  arrow.down.circle
arrow.left  arrow.right  arrow.up  arrow.up.message.fill  bell  bell.fill
bolt  bolt.fill  bubble.left  bubble.left.fill  calendar  checkmark
checkmark.circle  checkmark.circle.fill  chevron.down
chevron.down.square.fill  chevron.left  chevron.right
chevron.right.square.fill  chevron.up  clock  doc  doc.fill  doc.on.doc
doc.text  ellipsis  exclamationmark.triangle  eye  eye.slash  flame
flame.fill  folder  folder.fill  gear  gearshape  gearshape.fill  globe
house  house.fill  info.circle  line.3.horizontal  link  lock  lock.fill
magnifyingglass  message  message.fill  minus  minus.circle  paperplane
paperplane.fill  pause.fill  pencil  person  person.fill  pin  pin.fill
play.fill  plus  plus.circle  plus.circle.fill  rectangle.split.2x1.fill
sidebar.left  slider.horizontal.3  sparkles  square.and.arrow.up
square.and.pencil  star  star.fill  stop.fill  terminal  terminal.fill
text.alignleft  trash  trash.fill  tray  xmark  xmark.circle
xmark.circle.fill
```

## Make your own

A component is a function that returns an element:

```blood
fn person(
    o: oxy.native.Build<Msg>,
    name: str,
    letters: str,
) -> oxy.native.Element<Msg> {
    o.div(.{ className: "person" }, [
        o.avatar(letters.clone()),
        o.span(name.clone()),
    ])
}
```

`blood map --sig 'oxy.native.*'` lists all of ours with what they take, and [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) shows each one.

There is no text field with several lines and no picture element yet.
