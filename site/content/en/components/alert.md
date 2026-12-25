# Alert

Something that people should read before they go on. It stays in the page.

![A note, and a red one with a button](pictures/alert.png)

```blood
o.alert("No connection", "Your changes are saved here for now.")
o.alert("The backup failed", "The disk is full.", .{ variant: "danger" }, [
    o.button("Try again", .{ variant: "secondary", size: "small" }).onClick(.Open),
])
```

For a message that goes away by itself, use a [toast](toast.md). For a question that needs an answer now, use an [alert dialog](alert-dialog.md).

## What it takes

| Name | What it does |
|---|---|
| `title` | the first line |
| `text` | the second one |
| `variant` | `danger` is for what went wrong, and has another symbol |
| `children` | what comes after the text, such as a button |

## Its look

```css
.oxy-alert[variant=done] { border-color: seagreen; color: lightgreen }
```

`.oxy-title` in it is the first line.
