# Breadcrumb

Where the current page is: the pages above it, and then its own name.

![Files, then Pictures, then Summer](pictures/breadcrumb.png)

```blood
o.breadcrumb([
    o.a("Files").onClick(.Open),
    o.a("Pictures").onClick(.More),
    o.span("Summer"),
])
```

An `a` is a page that people can go back to, and a `span` is the current one. The arrows between them come by themselves.

## With a menu

When the way is long, a [menu](menu.md) can hold the middle of it.

![Three dots in the middle of the way](pictures/breadcrumb-menu.png)

```blood
o.breadcrumb([
    o.a("Files").onClick(.Open),
    o.menu(o.button("…", .{ variant: "link", ariaLabel: "More" }), [
        o.button("Pictures").onClick(.More),
        o.button("2026").onClick(.More),
    ]),
    o.span("Summer"),
])
```

## Its look

```css
.oxy-breadcrumb { gap: 10px; font-size: 13px }
.oxy-breadcrumb > a { color: plum }
```
