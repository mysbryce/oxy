# Components

Native apps have more than 50 components, from a button to a chart. They work with the keyboard and a screen reader, and they look good without any style of your own.

Each one has a page with pictures, examples and what it takes. A component is a function of `o`, and it goes wherever an element goes:

```blood
o.card(.{}, [
    o.item("Backup", "Every night", [o.badge("On")]),
    o.button("Back up now").onClick(.Save),
])
```

An element with an `onChange` gets the `value` of whatever somebody clicks in it. So a list, a group of radio buttons, tabs or a menu need only one message.

## Buttons

- [Button](components/button.md)
- [Button group](components/button-group.md)
- [Toggle](components/toggle.md)
- [Toggle group](components/toggle-group.md)

## Forms

- [Form](components/form.md)
- [Field](components/field.md)
- [Input](components/input.md)
- [Input group](components/input-group.md)
- [Number input](components/number-input.md)
- [Input OTP](components/input-otp.md)
- [Checkbox](components/checkbox.md)
- [Switch](components/switch.md)
- [Radio group](components/radio-group.md)
- [Select](components/select.md)
- [Combobox](components/combobox.md)
- [Slider](components/slider.md)
- [Calendar](components/calendar.md)
- [Date picker](components/date-picker.md)

There is no text field with several lines yet. It has to come from Blood first ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).

## Pages

- [Tabs](components/tabs.md)
- [Sidebar](components/sidebar.md)
- [Breadcrumb](components/breadcrumb.md)
- [Pagination](components/pagination.md)
- [Navigation menu](components/navigation-menu.md)
- [Accordion](components/accordion.md)
- [Carousel](components/carousel.md)
- [Resizable](components/resizable.md)

## Content

- [Card](components/card.md)
- [Item](components/item.md)
- [Log](components/log.md)
- [Table](components/table.md)
- [Data table](components/data-table.md)
- [Badge](components/badge.md)
- [Avatar](components/avatar.md)
- [Chart](components/chart.md)
- [Image](components/image.md)
- [Alert](components/alert.md)
- [Empty](components/empty.md)
- [Progress](components/progress.md)
- [Spinner](components/spinner.md)
- [Skeleton](components/skeleton.md)
- [Separator](components/separator.md)
- [Kbd](components/kbd.md)
- [Link](components/link.md)
- [Symbol](components/symbol.md)

## In front of the window

- [Dialog](components/dialog.md)
- [Alert dialog](components/alert-dialog.md)
- [Drawer](components/drawer.md)
- [Menu](components/menu.md)
- [Context menu](components/context-menu.md)
- [Menubar](components/menubar.md)
- [Popover](components/popover.md)
- [Hover card](components/hover-card.md)
- [Tooltip](components/tooltip.md)
- [Toast](components/toast.md)
- [Command](components/command.md)

## Change how they look

A component is made of the same elements that you use, and its look is a list of rules in Oxy's own style file. Yours are stronger, so you can change everything.

For one place, use the props, or the same names after it. On a menu or a popover, they are for the panel that opens:

```blood
o.card(.{ background: "#1b1430", borderRadius: 0.0 }, [...])
o.menu(o.button("File"), lines).width(260.0).className("wide")
```

For the whole app, write rules in a `.style` file. Each component has a class that starts with `oxy-`, and its page says which one. A `variant` or a `size` can have any name:

```css
.oxy-card { background: #1b1430; border-radius: 0 }
.oxy-drawer[side=right] { width: 460px; border-radius: 24px 0 0 24px }
.oxy-input-group > button { background: transparent }
button[variant=brand] { background: rebeccapurple }
```

[Style](style.md) has everything that a rule can say, and [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) has all of ours, to read or to copy.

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
