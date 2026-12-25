# Avatar

A person: the first letters of the name, or a picture, in a circle.

![Three sizes with letters, and one with a picture](pictures/avatar.png)

```blood
o.avatar("AL", .{ size: "small" })
o.avatar("AL")
o.avatar("AL", .{ size: "large" })
o.avatar("Oxy", .{ size: "large", src: "assets/icon.png" })
```

With a picture, a screen reader says the letters, or the `alt` when there is one.

## Several people

`avatar_group` puts them over one another. The last one can be a number.

![Four circles that lie over one another](pictures/avatar-group.png)

```blood
o.avatar_group([
    o.avatar("AL"),
    o.avatar("GH"),
    o.avatar("AT"),
    o.avatar("+3"),
])
```

## What it takes

| Name | What it does |
|---|---|
| `letters` | the first argument |
| `src` | a picture in the app's folder, as for an [image](image.md) |
| `size` | `small` or `large` |

## Its look

| Part | What it is |
|---|---|
| `.oxy-avatar` | the circle. For a square, set its `border-radius` |
| `.oxy-avatar-group` | the row |
| `.oxy-avatar-place` | the space for each one in the row, which is narrower than the circle |
