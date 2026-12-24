# 设置原生窗口的样式

`.style` 文件决定元素的外观。写法和 CSS 一样，支持桌面应用需要的那部分。`oxy` 会读取应用文件夹里所有的 `.style` 文件。

[code]

如果写错了，`oxy dev` 和 `oxy build` 会停下，并指出错在哪一行。

## 选择器

| 写法 | 对象 |
|---|---|
| `button`, `.card`, `#save` | 标签、类、id |
| `[variant=outline]`, `[type=...]`, `[role=...]`, `[size=...]`, `[side=...]`, `[orientation=...]` | 属性 |
| `:hover`, `:active`, `:checked`, `:disabled` | 状态 |
| `:first-child`, `:last-child` | 父元素里的第一个或最后一个 |
| `.card p`, `.card > p` | 内部所有层级，只限直接子元素 |
| `h1, h2` | 两者都选 |

`body` 就是窗口。

## 可用的名称

| 用途 | 名称 |
|---|---|
| 位置 | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow` |
| 尺寸 | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height`, `aspect-ratio` |
| 外观 | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| 文字 | `font-family`, `font-size`, `font-weight`, `text-align` |
| 窗口 | `app-region: drag`，用于可以拖动窗口的部分 |

尺寸的单位是 `px`。对 `width` 和 `height` 来说，`100%` 是全部可用空间，`fit-content` 是内容所需的大小。`padding` 和 `border-radius` 可以写一到四个尺寸，每条边和每个角也有自己的名字，例如 `padding-left` 和 `border-top-left-radius`。`aspect-ratio: 16 / 9` 根据宽度算出高度，如果只设了高度，就根据高度算出宽度。在 Blood 代码里写成数字：`.aspectRatio(16.0 / 9.0)`。图片会被拉伸成这个比例。`overflow` 设为 `auto` 可以滚动，设为 `hidden` 会裁掉放不下的部分。颜色可以用 CSS 的任何写法：十六进制、`rgb()`、`hsl()`、`oklch()` 或颜色名。

## 哪条规则生效

Oxy 自带的主题优先级最低，然后是你的样式文件，最高的是元素自己的属性。所以元素上写了 `.background("red")`，它就一定是红色。

## 字体

把字体文件放进应用的文件夹，声明一次名字即可。`oxy build` 会把它一起打包。

[code]

`monospace` 是系统的代码字体。没有 `font-family` 时，文字使用系统的默认字体。

## 从右到左

阿拉伯语、希伯来语和波斯语从右边开始。在第一个元素上写 `dir: "rtl"`，整个窗口就从右边开始。写在别的元素上，只影响它里面的内容。

[code]

行、菜单、滑块、方向键和 Oxy 自己的主题都会左右对调。在你自己的样式文件里，`left` 仍然是左边，和 CSS 一样。图表和 `code` 始终从左到右。

> [!WARNING]
> Blood 目前还不能正确显示这些语言。在 Windows 上，字母的顺序是错的。在 Linux 上，如果文字里有数字或拉丁字母，或者超过一行，顺序也会出错。在 Blood 修好之前（[blood#2076](https://github.com/anomalyco/blood/issues/2076)、[blood#2487](https://github.com/anomalyco/blood/issues/2487)），能用的只有布局。

## 由系统决定的部分

获得焦点的控件，外框颜色和它的文字相同。空的输入框如果没有 `placeholder`，就显示自己的名字。
