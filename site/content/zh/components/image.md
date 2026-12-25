# Image

来自 PNG 或 JPEG 文件的图片。

![两种尺寸的 Oxy 标志](pictures/image.png)

[code]

`src` 从应用的文件夹开始算起，`oxy build` 会把 `assets` 文件夹一起带上。完整路径也可以，例如从[文件对话框](../desktop.md)得到的路径。

只写 `width` 或只写 `height` 时，图片保持原来的比例。两个都不写，就用文件本身的大小。

## 固定比例的框

`aspectRatio` 为某样东西预留位置，例如还在加载的视频。它是宽度除以高度。

![一个宽 16、高 9 的框](pictures/image-ratio.png)

[code]

用在 `img` 上时，图片会被拉伸成这个比例。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `src` | 文件 |
| `alt` | 用文字说明图片的内容。屏幕阅读器会读出它，文件读不出来时也会显示它 |
| `width`, `height` | 尺寸 |
| `borderRadius` | 圆角 |
