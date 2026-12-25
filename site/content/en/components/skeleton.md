# Skeleton

Keeps the place of something that is still loading, so that nothing jumps when it is there.

![A circle and two lines](pictures/skeleton.png)

```blood
o.div(.{ flexDirection: "row", alignItems: "center" }, [
    o.skeleton(.{ width: 44.0, height: 44.0, borderRadius: 22.0 }),
    o.div(.{ gap: 8.0 }, [
        o.skeleton(.{ width: 180.0 }),
        o.skeleton(.{ width: 120.0 }),
    ]),
])
```

Give each one the size of what comes later. Without a `height`, it is as high as a line of text.

## What it takes

| Name | What it does |
|---|---|
| `width`, `height` | the size of what comes later |
| `borderRadius` | half of its size makes a circle |

## Its look

```css
.oxy-skeleton { background: #1b1430 }
```
