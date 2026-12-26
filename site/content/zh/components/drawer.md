# Drawer

从窗口边缘滑入的面板，用于需要比[对话框](dialog.md)更多空间的内容。

![窗口右边缘的面板](pictures/drawer.png)

[code]

带 `flexGrow` 和 `overflow` 的部分占据标题和按钮之间的空间，并且可以滚动。

## 从其他方向

![窗口下边缘的面板](pictures/drawer-bottom.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `open` | 是否显示 |
| `side` | `left`、`right`、`top` 或 `bottom`。不写时是 `right` |
| `size` | `small` 或 `large`，用于 `left` 和 `right`。也可以给它一个 `width` |
| `onClose` | 按 Escape 键和点击面板外部时发送的消息 |
| `ariaLabel` | 给屏幕阅读器用的名称 |

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 依次移过里面的控件 |
| Escape | 发送 `onClose` |

## 外观

[code]
