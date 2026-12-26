# Select

一个可以展开的列表，用于从很多选项中选一个。

![打开的尺寸列表](pictures/select.png)

[code]

`onChange` 收到选项的 `value`。没有 `value` 的选项会给出它的文字。

## 还没有选择时

没有任何选项匹配 `value` 时，选择框显示它的 `placeholder`。

![请人选择国家的选择框](pictures/select-placeholder.png)

[code]

## 分组

`span` 是下面几个选项的标题，`hr` 是它们之间的分隔线。

![带两个标题和一条线的列表](pictures/select-group.png)

[code]

列表很长时，[组合框](combobox.md)带有搜索框。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 选中的 `option` 的 `value` |
| `onChange` | 收到新选中选项的 `value` |
| `placeholder` | 什么都没选时显示的文字 |
| `disabled` | 禁用它。写在某个 `option` 上时，只禁用那一项 |

## 键盘

| 按键 | 作用 |
|---|---|
| Enter, Space | 打开列表，并选择选项 |
| Up, Down, Home, End | 在选项间移动 |
| Escape | 关闭列表 |

## 外观

| 部分 | 说明 |
|---|---|
| `select` | 关闭时的样子 |
| `.oxy-menu` | 列表。它不会比选择框窄 |
| `option:checked` | 选中的选项 |
