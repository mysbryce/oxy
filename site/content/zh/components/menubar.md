# Menubar

一排菜单，例如 File 和 Edit。

![三个名称，第一个菜单是打开的](pictures/menubar.png)

[code]

它适合有[自己标题栏](../windows.md)的窗口，或者应用的某个部分，例如编辑器。其他窗口都有放系统自带菜单的位置，由 `oxy.desktop.set_menu` 填充。见[系统功能](../desktop.md)。

某个菜单打开时，只要把鼠标移到旁边的名称上，就能打开那个菜单。

## 接收的内容

`menubar` 接收一个[菜单](menu.md)列表。`ariaLabel` 是给屏幕阅读器用的名称。

## 键盘

| 按键 | 作用 |
|---|---|
| Enter, Space | 打开菜单 |
| Left, Right | 打开前一个或后一个菜单 |
| Up, Down, Home, End | 在各行间移动 |
| Escape | 关闭菜单 |

## 外观

[code]
