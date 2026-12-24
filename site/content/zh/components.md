# 组件

原生应用大约有 40 个组件。它们支持键盘和屏幕阅读器，不写任何样式也很好看。

## 按钮

![各种按钮、切换按钮和菜单](pictures/actions.png)

[code]

`variant` 可以是 `secondary`、`outline`、`ghost`、`danger` 和 `link`。`button_group` 把几个按钮连在一起。

## 表单

![带日历和滑块的表单](pictures/forms.png)

[code]

`input` 可以是文本框、`checkbox`、开关（`role: "switch"`）或滑块（`type: "range"`）。`field` 在控件上方显示名称，在下方显示说明或错误。

带有 `onChange` 的元素会收到其中被点击项的 `value`。因此列表、单选按钮组、标签页和菜单都只需要一条消息。

## 内容

![标签页、表格、消息和卡片](pictures/content.png)

[code]

还有 `sidebar`、`breadcrumb`、`pagination`、`accordion`、`avatar`、`empty`、`spinner`、`skeleton`、`hr` 和 `kbd`。

## 窗口前面的内容

![窗口前面的对话框](pictures/windows.png)

[code]

菜单和弹出层会自己打开和关闭。按 Escape 键关闭，在菜单里用方向键移动。`o.hover_card` 和 `o.popover` 一样接收两样东西，鼠标停在第一样上时显示第二样。键盘打不开它，所以里面的内容也要能在别处找到。`side: "right"` 让对话框靠右显示。在任何元素上写 `title: "text"`，就会成为它的提示文字。

## 全部组件

| 用途 | 组件 |
|---|---|
| 按钮 | `button`, `button_group`, `toggle`, `toggle_group` |
| 表单 | `field`, `input`, `input_group`, `select`, `combobox`, `radio_group`, `calendar`, `date_picker` |
| 页面 | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details` |
| 内容 | `card`, `item`, `table`, `badge`, `avatar`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `kbd`, `code`, `a`, `i` |
| 窗口前面 | `dialog`, `menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` 显示图标，`command` 是带有操作列表的搜索框。

## 改变外观

每个组件都有一个以 `oxy-` 开头的类。你可以在 `.style` 文件里修改它，也可以添加自己的 variant：

[code]

## 符号

`o.i("star")` 显示一个符号，`.child(o.i("star"))` 把它放进按钮里。可用的名字如下：

[code]

## 自己写组件

组件就是返回元素的函数：

[code]

`blood map --sig 'oxy.native.*'` 会列出所有组件和它们的参数，[examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) 里有每个组件的示例。

目前还没有多行文本框，也没有图片元素。
