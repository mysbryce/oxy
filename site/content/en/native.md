# Draw a native window

A native window is a tree of elements. `view` makes the whole tree from the state, and Oxy draws it on the graphics card, with no browser in between.

```blood
fn view(s: State, o: oxy.native.Build<Msg>) -> oxy.native.Element<Msg> {
    o.div(.{ className: "card" }, [
        o.h1("Count: ${s.count}"),
        o.button("Add").onClick(.Add),
    ])
}
```

## Elements and props

Elements have the names of HTML, and props have the names of React. Text comes first, then the props, then the children. Every prop also works as a call, so these two lines are the same:

```blood
o.button("Add", .{ className: "quiet", borderRadius: 6.0 }).onClick(.Add)
o.button("Add").className("quiet").borderRadius(6.0).onClick(.Add)
```

| Kind | Elements |
|---|---|
| Boxes | `div`, `ul`, `li`, `hr` |
| Text | `h1`, `h2`, `h3`, `p`, `span`, `label`, `code`, `kbd`, `a` |
| Controls | `button`, `input`, `select`, `option` |
| Tables | `table`, `tr`, `th`, `td` |
| More | `details`, `summary`, `dialog`, `popover`, `progress`, `img`, `i` for symbols, `canvas` |

[Components](components.md) has everything that is made of these.

## Events

An event sends a message. For what a person types or picks, give the name of a message that takes text:

```blood
o.input(.{ value: s.name.clone(), placeholder: "Your name" }).onChange(Msg.Rename)
```

`view` only reads the state, so text that goes into an element needs `.clone()`.

## Lists

Make the children in a loop. Give each one a `key`, so that Oxy knows which is which when the list changes:

```blood
let rows: Vec<oxy.native.Element<Msg>> = []
for task in s.tasks { rows.push(o.li(.{ key: task.clone() }, [o.span(task.clone())])) }
o.ul(.{}, rows)
```

A list of hundreds of rows gets slow when Oxy draws all of them. Give the rows a `height` and `content-visibility: auto`, and it draws only those near what the window shows:

```css
.files { height: 300px; overflow: auto }
.files li { height: 36px; padding: 0 12px; content-visibility: auto }
```

With 1000 rows, a drawing then takes 9 ms in place of 20. `view` still makes every row, so keep it simple. In a test, all rows are there, and `.Click` finds the last one too.

## Your own drawing

```blood
fn draw(mut c: oxy.native.Canvas) {
    c.fillStyle = "#4a7ff2"
    c.fillRect(0.0, 0.0, 50.0, 80.0)
}
```

`o.canvas(draw, .{ width: 200.0, height: 80.0 }, [])` shows it, and the elements in its list are in front of it.

## Pictures

Put the files in a folder `assets` in your app, and write their path in `src`:

```blood
o.img(.{ src: "assets/cat.png", alt: "A grey cat", width: 240.0 })
```

PNG and JPEG work, up to 8192 pixels on each side. With only a `width` or only a `height`, the picture keeps its shape. Without both, it has the size of the file. `alt` says what the picture shows: a button with only a picture gets its name from it, and people read it when the file is missing. `oxy build` copies `assets` next to the program.

## Screen readers

A control's name is its words or its `label`. A button with only a symbol needs one: `.ariaLabel("Remove Milk")`. Tests find controls by the same name.
