# Symbol

A small picture by its name, as large as the text around it.

![A folder, a star and a bell](pictures/symbol.png)

```blood
o.i("folder.fill")
o.i("star.fill", .{ color: "var(--accent)" })
o.i("bell", .{ fontSize: 24.0 })
```

A screen reader leaves symbols out, so a button with only a symbol needs an `ariaLabel`.

## All of them

![Every symbol with its name](pictures/symbol-all.png)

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

This is how they look on Windows. On Linux, Blood draws them with plain characters, so some are simpler: `magnifyingglass` is a `?` there.

`chevron.forward` and `chevron.backward` are ours. They point to where the text goes and where it comes from, also in a window that goes [from right to left](../style.md).

## What it takes

| Name | What it does |
|---|---|
| `name` | one of the names above, and the first argument |
| `fontSize` | how large it is |
| `color` | its color |
