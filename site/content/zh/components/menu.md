# Menu

点击后打开一个操作列表的按钮。

![打开的菜单，带快捷键和分隔线](pictures/menu.png)

[code]

第一个参数是用来打开菜单的东西，第二个参数是它的各行。它会自己打开和关闭，所以应用不需要为此准备消息。`hr` 分隔各行，`span` 是下面几行的标题。

## 所有行共用一条消息

菜单带有 `onChange` 时，它收到被选中那一行的 `value`。`checked` 标记一行。

![带标题和一个选中行的菜单](pictures/menu-value.png)

[code]

## 其他菜单

| 用途 | 使用 |
|---|---|
| 点击鼠标右键 | [右键菜单](context-menu.md) |
| 排成一行的 File、Edit 和 View | [菜单栏](menubar.md)，或者[系统功能](../desktop.md)里的系统自带菜单 |
| 行以外的其他内容 | [弹出层](popover.md) |

## 接收的内容

| 名称 | 作用 |
|---|---|
| `control` | 打开菜单的按钮 |
| `items` | 它的各行：`button`、`hr` 和 `span` |
| `onChange` | 收到某一行的 `value` |
| `disabled` | 写在某一行上时，停用该行 |

接在它后面的属性（例如 `.width(260.0)`）作用于面板。

## 键盘

| 按键 | 作用 |
|---|---|
| Enter, Space | 打开菜单，并选择一行 |
| Up, Down, Home, End | 在各行间移动 |
| Escape | 关闭菜单 |

## 外观

`.oxy-menu` 是面板，[选择框](select.md)的面板也是它：

[code]
