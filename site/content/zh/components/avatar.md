# Avatar

代表一个人：圆圈里是名字的首字母，或者一张图片。

![三种尺寸的字母头像，以及一个图片头像](pictures/avatar.png)

[code]

有图片时，屏幕阅读器读出这些字母；提供了 `alt` 时则读它。

## 多个人

`avatar_group` 让它们叠在一起。最后一个可以是数字。

![四个互相叠着的圆圈](pictures/avatar-group.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `letters` | 第一个参数 |
| `src` | 应用文件夹里的图片，和[图片](image.md)一样 |
| `size` | `small` 或 `large` |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-avatar` | 圆圈。要做成方形，就设置它的 `border-radius` |
| `.oxy-avatar-group` | 这一排 |
| `.oxy-avatar-place` | 这一排里每个头像占的位置，比圆圈窄 |
