# Resizable

两个部分，中间有一条可以拖动的线。

![列表和页面，中间有一条线](pictures/resizable.png)

[code]

第一部分一开始使用它自己的 `width`。拖动线时，它的 `minWidth` 和 `maxWidth` 一直有效，第二部分的 `minWidth` 也是。

## 上下排列

![线上面是页面，下面是消息](pictures/resizable-vertical.png)

[code]

## 保持大小

窗口在关闭前会一直记住这个大小。要留到下次启动，可以在松开鼠标时通过 `onChange` 接收它，单位是点，形式是文字。用[设置](../desktop.md)保存它，下次作为 `width` 传回去。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `first`, `second` | 两个部分 |
| `orientation` | `vertical` 让它们上下排列，这时大小指的是 `height` |
| `onChange` | 以文字形式收到第一部分的新大小 |
| `ariaLabel` | 这条线给屏幕阅读器用的名称 |

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 移到这条线上 |
| Arrow keys | 每次移动 16 点 |

## 外观

[code]
