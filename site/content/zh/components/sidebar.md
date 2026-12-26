# Sidebar

应用的各个页面，在窗口一侧上下排列。

![侧边栏里有四个页面，旁边是打开的那个](pictures/sidebar.png)

[code]

每一项接收它的 `value`、文字和一个[符号](symbol.md)的名称。

## 带标题

里面可以放任何元素，例如一组页面上方的小标题。

![两组页面，每组上面有标题](pictures/sidebar-group.png)

[code]

要让用户自己决定它的宽度，就把它放进[可调整大小的面板](resizable.md)里。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 当前打开的页面的 `value` |
| `onChange` | 收到新选中页面的 `value` |

## 外观

[code]
