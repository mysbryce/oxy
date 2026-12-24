# Components

Native apps have more than 50 components. They work with the keyboard and a screen reader, and they look good without any style of your own.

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

The variants are `secondary`, `outline`, `ghost`, `danger` and `link`.

`button_group` joins buttons into one piece. A text, a field or a menu can be in it too, and `orientation: "vertical"` puts them below each other. With a `value`, it shows which button is the chosen one:

```blood
o.button_group(.{}, [
    o.button("Save").onClick(.Save),
    o.menu(o.button("", .{ size: "icon", ariaLabel: "More" }).child(o.i("chevron.down")), [
        o.button("Save a copy").onClick(.Copy),
    ]),
])
```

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

`field` puts a name above a control, and help or a mistake below it. With `orientation: "horizontal"`, the control is on the right. A slider is an `input` with `type: "range"`.

```blood
o.checkbox("Save on exit", .{ checked: s.save }).onClick(.Save)
o.toggle_switch("Sync", .{ checked: s.sync, variant: "card" }, "Every hour")
    .onClick(.Sync)
o.number_input(.{ value: s.count.clone(), min: 1.0, max: 9.0 }).onChange(Msg.Count)
o.input_otp(6, .{ value: s.code.clone() }).onChange(Msg.Code)
```

`variant: "card"` puts a border around a checkbox, a switch or a radio button, and the text after the props is a second line.

### Groups

![Fields and buttons in groups](pictures/groups.png)

`input_group` is one border around a field and what belongs to it. Write the parts in the order that people see them. An `addon` is a part with its own background, for one of the ends:

```blood
o.input_group(.{}, [o.i("magnifyingglass"), search, o.kbd("Ctrl+K")])
o.input_group(.{}, [o.addon(.{}, [o.span("https://")]), address])
o.input_group(.{}, [email, o.button("Send").onClick(.Send)])
o.input_group(.{ size: "large" }, [o.span("€"), price, o.span("EUR")])
```

`search`, `address`, `email` and `price` are inputs. A `select` and a `menu` work there too. `disabled: true` on the group is for everything in it.

An element with an `onChange` gets the `value` of whatever somebody clicks in it. So a list, a group of radio buttons, tabs or a menu need only one message.

## Content

![Tabs, and a card with a person, labels and a progress bar](pictures/content.png)

```blood
o.tabs(.{ value: s.tab.clone() }, [
    o.tab("all", "All"),
    o.tab("done", "Done"),
]).onChange(Msg.Tab)

o.card(.{}, [
    o.item("Backup", "Every night", [o.badge("On")]),
    o.progress(.{ value: "60" }),
])

o.alert("No connection", "Your changes are saved here for now.")
o.avatar("AL", .{ src: "assets/ada.png", size: "large" })
o.avatar_group([o.avatar("AL"), o.avatar("GH"), o.avatar("+3")])
```

`data_table` is a `table` with titles that sort it. The app gets `name`, or `-name` for the other direction, and sorts its rows itself:

```blood
o.data_table([
    .{ title: "Name", key: "name" },
    .{ title: "Size", width: 90.0, textAlign: "right" },
], rows, .{ value: s.order.clone() }).onChange(Msg.Order)
```

Each of the `rows` is an `o.tr` with an `o.td` for each column. `checked: true` marks it as chosen.

### Charts

![Bars for two kinds of fruit, and the numbers of one month](pictures/charts.png)

```blood
o.chart(["January", "February", "March"], [
    o.series("Web", [186.0, 305.0, 237.0]),
    o.series("App", [80.0, 200.0, 120.0]),
], .{ type: "line", ariaLabel: "Visitors" })

o.chart([], [
    o.series("Windows", [62.0]),
    o.series("Linux", [38.0]),
], .{ type: "pie", variant: "donut" }, .Some(percent))
```

The `type` is `bar`, `line`, `area` or `pie`. `variant: "stacked"` puts the bars of one month on top of each other. A pie has one number in each series, and no labels.

`percent` is a function in your app that takes an `f32` and returns a text, such as `62 %`. Without one, people see the plain numbers. Write `std.f32.NAN` for a number that is missing.

The numbers of a month are shown while the mouse is on it. A screen reader reads all of them.

## Panels

![A navigation menu that is open, two parts with a line between them, and a carousel](pictures/panels.png)

```blood
o.resizable(files.width(200.0).minWidth(120.0), page)
o.carousel(s.slide, [first, second, third]).onChange(Msg.Slide)

o.navigation_menu([
    o.navigation_item("Learn", [
        o.navigation_link("First app", "A window with a counter.")
            .onClick(.FirstApp),
    ]),
    o.button("News").onClick(.News),
])
```

People move the line between the two parts of a `resizable`. To keep the size for the next start, take it with `onChange` and save it. A `carousel` shows one child at a time, and `s.slide` starts at 1.

A `navigation_menu` has the main places of an app. While one of them is open, the mouse and the left and right arrow keys go to the next one.

## In front of the window

![A dialog in front of the window](pictures/windows.png)

```blood
o.alert_dialog("Delete the file?", "Nobody can bring it back.", .{ open: s.asks }, [
    o.button("Keep it", .{ variant: "secondary" }).onClick(.Cancel),
    o.button("Delete it", .{ variant: "danger" }).onClick(.Delete),
]).onClose(.Cancel)

o.drawer(.{ open: s.settings, side: "right", ariaLabel: "Settings" }, [
    o.header(.{}, [o.h2("Settings"), o.p("For this computer")]),
    o.div(.{ flexGrow: 1.0, overflow: "auto" }, fields),
    o.footer(.{}, [o.button("Done").onClick(.Close)]),
]).onClose(.Close)

o.menu(o.button("File"), [
    o.button("Open", .{ value: "open" }),
    o.button("Close", .{ value: "close" }),
]).onChange(Msg.Menu)

o.popover(o.button("More"), [o.p("Anything can be in here.")])
o.toasts([o.toast("Deleted", "notes.txt", .{}, [o.button("Undo").onClick(.Undo)])])
```

Menus and popovers open and close by themselves. Escape closes them, and the arrow keys move in a menu. A `span` in a menu is a title for the lines below it, and an `hr` separates them. `title: "text"` on any element is its tooltip.

- `dialog` can have anything in it. `alert_dialog` is for a question that needs an answer, so a click next to it does not close it.
- `drawer` slides in from the `side`: `left`, `right`, `top` or `bottom`. Its `size` is `small` or `large`, or give it a `width`.
- `menubar` is a row of menus, for a window with its own title bar. Other windows have the system's own menu, from [Desktop features](desktop.md).
- `context_menu` takes the same two things as `menu`, and opens where somebody clicks the first with the right mouse button.
- `hover_card` also takes two things, and shows the second while the mouse rests on the first.

The keyboard does not reach a context menu or a hover card, so people must find what is in them somewhere else too.

## All of them

| For | Components |
|---|---|
| Buttons | `button`, `button_group`, `toggle`, `toggle_group` |
| Forms | `field`, `input`, `input_group`, `addon`, `checkbox`, `toggle_switch`, `radio_group`, `select`, `combobox`, `number_input`, `input_otp`, `calendar`, `date_picker` |
| Pages | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details`, `navigation_menu`, `carousel`, `resizable`, `header`, `footer` |
| Content | `card`, `item`, `table`, `data_table`, `badge`, `avatar`, `avatar_group`, `chart`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `separator`, `kbd`, `code`, `a`, `i` |
| In front of the window | `dialog`, `alert_dialog`, `drawer`, `menu`, `menubar`, `context_menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` shows a symbol, and `command` is a search field with a list of actions.

## Change how they look

A component is made of the same elements that you use, and its look is a list of rules in Oxy's own style file. Yours are stronger, so you can change everything.

For one place, use the props, or the same names after it. On a menu or a popover, they are for the panel that opens:

```blood
o.card(.{ background: "#1b1430", borderRadius: 0.0 }, [...])
o.menu(o.button("File"), lines).width(260.0).className("wide")
```

For the whole app, write rules in a `.style` file. Each component has a class that starts with `oxy-`, and so have its parts. A `variant` or a `size` can have any name:

```css
.oxy-card { background: #1b1430; border-radius: 0 }
.oxy-drawer[side=right] { width: 460px; border-radius: 24px 0 0 24px }
.oxy-input-group > button { background: transparent }
button[variant=brand] { background: rebeccapurple }
```

| Part | Where it is |
|---|---|
| `.oxy-lines`, `.oxy-title` | the two lines of an `item`, an `alert`, a `toast` or a choice with help, and the first of them |
| `.oxy-choice` | the label of a `checkbox`, a `toggle_switch` or a `radio`, also with `:checked` |
| `.oxy-menu`, `.oxy-popover` | the panel of a menu or a select, and of a popover |
| `.oxy-addon`, `.oxy-error` | the end of an `input_group`, and what is wrong in a `field` |
| `.oxy-handle`, `.oxy-dot`, `.oxy-slide` | the line of a `resizable`, and the dots and the child of a `carousel` |
| `.oxy-sort` | a title of a `data_table` that sorts it |
| `.oxy-navigation-panel` | what opens below a `navigation_item` |
| `.oxy-series-1` to `.oxy-series-8` | the `color` of each series in a `chart`, in their order |

[component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) has every rule, to read or to copy.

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

On Linux, Blood draws them with plain characters, so some look simpler. `magnifyingglass` is a `?` there.

`chevron.forward` and `chevron.backward` are ours. They point to where the text goes and where it comes from, also in a window that goes [from right to left](style.md).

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

There is no text field with several lines yet. It has to come from Blood first ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).
