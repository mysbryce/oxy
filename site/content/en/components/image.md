# Image

A picture from a PNG or JPEG file.

![The logo of Oxy in two sizes](pictures/image.png)

```blood
o.img(.{ src: "assets/icon.png", alt: "The logo of Oxy", width: 96.0 })
o.img(.{ src: "assets/icon.png", alt: "The logo of Oxy", width: 48.0, borderRadius: 12.0 })
```

`src` starts at the app's folder, and `oxy build` takes the folder `assets` along. A full path works too, such as one from the [file dialog](../desktop.md).

With only a `width` or only a `height`, the picture keeps its shape. Without both, it is as large as the file says.

## A box with a fixed shape

`aspectRatio` keeps the space for something, such as a video that is still loading. It is the width divided by the height.

![A box that is sixteen wide and nine high](pictures/image-ratio.png)

```blood
o.div(.{
    width: 240.0,
    aspectRatio: 16.0 / 9.0,
    background: "var(--raised)",
    borderRadius: 8.0,
    alignItems: "center",
    justifyContent: "center",
}, [o.i("play.fill")])
```

On an `img`, it stretches the picture into that shape.

## What it takes

| Name | What it does |
|---|---|
| `src` | the file |
| `alt` | what the picture shows, in words. A screen reader says it, and it shows when the file cannot be read |
| `width`, `height` | its size |
| `borderRadius` | round corners |
