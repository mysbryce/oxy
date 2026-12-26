# Navigation menu

把应用的主要页面排成一行。其中一些会打开带链接的面板。

![打开的面板，里面有三个链接](pictures/navigation-menu.png)

[code]

`o.navigation_item` 打开一个面板，按钮则直接前往对应的页面。某个面板打开时，只要把鼠标移到旁边的名称上，就能打开那个面板。

## 接收的内容

| 部分 | 接收什么 |
|---|---|
| `navigation_menu` | 它的各项组成的列表 |
| `navigation_item` | 它的文字，以及面板里的链接 |
| `navigation_link` | 标题、一行说明，然后是 `onClick` |

点击链接后面板关闭。如果应用的页面很多，[侧边栏](sidebar.md)可以把它们一次全部显示出来。

## 键盘

| 按键 | 作用 |
|---|---|
| Enter, Space | 打开面板，并前往链接 |
| Up, Down | 在链接间移动 |
| Left, Right | 打开前一个或后一个面板 |
| Escape | 关闭面板 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-navigation` | 这一排 |
| `.oxy-navigation-panel` | 在某一项下面打开的部分 |
| `.oxy-navigation-link` | 带两行文字的链接 |
