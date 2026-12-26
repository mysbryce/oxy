# Tabs

一排名称，其中一个是打开的。应用在下面显示它对应的内容。

![三个标签页，以及第一个的文字](pictures/tabs.png)

[code]

每个标签页接收它的 `value` 和文字。标签页不知道自己打开什么内容，所以 `match` 可以放在窗口里的任何位置。

## 占满窗口宽度

![平分整个宽度的标签页](pictures/tabs-wide.png)

[code]

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 打开的标签页的 `value` |
| `onChange` | 收到新选中标签页的 `value` |

整个应用的页面，用[侧边栏](sidebar.md)或[导航菜单](navigation-menu.md)。

## 键盘

| 按键 | 作用 |
|---|---|
| Tab | 移到下一个名称 |
| Space, Enter | 打开它 |

## 外观

[code]
