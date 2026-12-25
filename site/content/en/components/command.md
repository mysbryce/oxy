# Command

A search field above a list of everything that an app can do.

![A search field with three lines below it](pictures/command.png)

```blood
o.command(s.query, [
    o.option("New file", .{ value: "new" }),
    o.option("Open settings", .{ value: "settings" }),
    o.option("Show the guide", .{ value: "guide" }),
], Msg.Query).onChange(Msg.Run)
```

Oxy leaves out the lines that do not have the searched text in them. `onChange` gets the `value` of the line that somebody chooses.

## In front of the window

Most apps open it with a shortcut such as Ctrl+K, in a [dialog](dialog.md):

![The same list in a dialog](pictures/command-dialog.png)

```blood
o.dialog(.{ open: s.searches, ariaLabel: "Search" }, [
    o.command(s.query, [
        o.option("New file", .{ value: "new" }),
        o.option("Open settings", .{ value: "settings" }),
        o.option("Show the guide", .{ value: "guide" }),
    ], Msg.Query),
]).onChange(Msg.Run).onClose(.Close)
```

The shortcut comes from the [desktop features](../desktop.md). To choose one value from a long list in a form, use a [combobox](combobox.md).

## What it takes

| Name | What it does |
|---|---|
| `query` | the text in the search |
| `options` | everything that people can find |
| `onQuery` | the message for the search |
| `placeholder` | what the empty search says: `Search` |
| `none` | what it says when nothing fits: `Nothing found` |
| `onChange` | gets the `value` of the chosen line |

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes from the search to the lines |
| Enter, Space | chooses a line |

## Its look

| Part | What it is |
|---|---|
| `.oxy-command` | the search with the list |
| `.oxy-options` | the list |
