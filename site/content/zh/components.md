# 组件

原生应用有 50 多个组件。它们支持键盘和屏幕阅读器，不写任何样式也很好看。

## 按钮

![各种按钮、切换按钮和菜单](pictures/actions.png)

[code]

`variant` 可以是 `secondary`、`outline`、`ghost`、`danger` 和 `link`。

`button_group` 把几个按钮连成一体，里面也可以放文字、输入框或菜单。`orientation: "vertical"` 让它们上下排列。加上 `value`，值相同的按钮会显示为已选中：

[code]

## 表单

![带日历和滑块的表单](pictures/forms.png)

[code]

`field` 在控件上方显示名称，在下方显示说明或错误。加上 `orientation: "horizontal"`，控件就在右边。滑块是 `type: "range"` 的 `input`。

[code]

`variant: "card"` 给复选框、开关或单选按钮加上边框，属性后面的文字是第二行。

### 组合

![组合在一起的输入框和按钮](pictures/groups.png)

`input_group` 用一个边框把输入框和它的附属内容围在一起。各部分按显示的顺序写。`addon` 是有自己背景的部分，放在两端：

[code]

`search`、`address`、`email` 和 `price` 都是 input，也可以放 `select` 或 `menu`。给整组加上 `disabled: true`，里面的一切都会停用。

带有 `onChange` 的元素会收到其中被点击项的 `value`。因此列表、单选按钮组、标签页和菜单都只需要一条消息。

## 内容

![标签页，以及带有人物、标签和进度条的卡片](pictures/content.png)

[code]

`data_table` 是可以点击表头排序的 `table`。应用会收到 `name`，反方向则是 `-name`，然后自己给各行排序：

[code]

`rows` 里的每一行都是一个 `o.tr`，每一列对应一个 `o.td`。`checked: true` 表示这一行已选中。

### 图表

![两种水果的柱状图，以及其中一个月的数字](pictures/charts.png)

[code]

`type` 可以是 `bar`、`line`、`area` 或 `pie`。`variant: "stacked"` 会把同一个月的柱子叠在一起。饼图的每个系列只有一个数字，也没有标签。

`percent` 是你应用里的一个函数，接收 `f32`，返回 `62 %` 这样的文字。不写的话，显示的就是原来的数字。缺少的数字写成 `std.f32.NAN`。

鼠标停在某个月上时，会显示这个月的数字。屏幕阅读器会读出全部数字。

## 面板

![打开的导航菜单、中间有分隔线的两个部分和轮播](pictures/panels.png)

[code]

`resizable` 两个部分之间的线可以拖动。想在下次启动时保持大小，就用 `onChange` 接收并保存它。`carousel` 一次显示一个子元素，`s.slide` 从 1 开始。

`navigation_menu` 放的是应用的主要去处。其中一个打开时，用鼠标或左右方向键就能换到旁边那个。

## 窗口前面的内容

![窗口前面的对话框](pictures/windows.png)

[code]

菜单和弹出层会自己打开和关闭。按 Escape 键关闭，在菜单里用方向键移动。菜单里的 `span` 是下面几行的标题，`hr` 是分隔线。在任何元素上写 `title: "text"`，就会成为它的提示文字。

- `dialog` 里可以放任何内容。`alert_dialog` 用于必须回答的问题，点击它旁边不会关闭。
- `drawer` 从 `side` 指定的一侧滑出：`left`、`right`、`top` 或 `bottom`。`size` 是 `small` 或 `large`，也可以用 `width` 指定宽度。
- `menubar` 是一排菜单，适合有自己标题栏的窗口。其他窗口可以用系统自带的菜单，见[使用系统功能](desktop.md)。
- `context_menu` 和 `menu` 一样接收两样东西，在第一样上点击鼠标右键时，就在那个位置打开。
- `hover_card` 也接收两样东西，鼠标停在第一样上时显示第二样。

键盘打不开右键菜单和悬停卡片，所以里面的内容也要能在别处找到。

## 全部组件

| 用途 | 组件 |
|---|---|
| 按钮 | `button`, `button_group`, `toggle`, `toggle_group` |
| 表单 | `field`, `input`, `input_group`, `addon`, `checkbox`, `toggle_switch`, `radio_group`, `select`, `combobox`, `number_input`, `input_otp`, `calendar`, `date_picker` |
| 页面 | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details`, `navigation_menu`, `carousel`, `resizable`, `header`, `footer` |
| 内容 | `card`, `item`, `table`, `data_table`, `badge`, `avatar`, `avatar_group`, `chart`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `separator`, `kbd`, `code`, `a`, `i` |
| 窗口前面 | `dialog`, `alert_dialog`, `drawer`, `menu`, `menubar`, `context_menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` 显示图标，`command` 是带有操作列表的搜索框。

## 改变外观

组件由你也在用的那些元素组成，外观则是 Oxy 自己的样式文件里的规则。你的规则优先级更高，所以什么都可以改。

只改一处时，用属性，或者在后面接上同名的调用。对菜单和弹出层来说，它们作用于打开的面板：

[code]

要改整个应用，就在 `.style` 文件里写规则。每个组件都有一个以 `oxy-` 开头的类，它的各个部分也有。`variant` 和 `size` 可以用任何名字：

[code]

| 部分 | 位置 |
|---|---|
| `.oxy-lines`, `.oxy-title` | `item`、`alert`、`toast` 或带说明的选项里的两行文字，以及其中的第一行 |
| `.oxy-choice` | `checkbox`、`toggle_switch` 或 `radio` 的标签，也可以加 `:checked` |
| `.oxy-menu`, `.oxy-popover` | 菜单或 select 的面板，以及弹出层的面板 |
| `.oxy-addon`, `.oxy-error` | `input_group` 的两端，以及 `field` 里的错误 |
| `.oxy-handle`, `.oxy-dot`, `.oxy-slide` | `resizable` 的线，以及 `carousel` 的圆点和当前的子元素 |
| `.oxy-sort` | `data_table` 里可以点击排序的表头 |
| `.oxy-navigation-panel` | 在 `navigation_item` 下面打开的部分 |
| `.oxy-series-1` 到 `.oxy-series-8` | `chart` 里每个系列的 `color`，按系列的顺序使用 |

所有规则都在 [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) 里，可以查看，也可以复制。

## 符号

`o.i("star")` 显示一个符号，`.child(o.i("star"))` 把它放进按钮里。可用的名字如下：

[code]

在 Linux 上，Blood 用普通字符绘制符号，所以有些会比较简单，例如 `magnifyingglass` 显示为 `?`。

`chevron.forward` 和 `chevron.backward` 是 Oxy 自己的名字，分别指向文字前进的方向和文字开始的方向。在[从右到左](style.md)的窗口里，方向也是对的。

## 自己写组件

组件就是返回元素的函数：

[code]

`blood map --sig 'oxy.native.*'` 会列出所有组件和它们的参数，[examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) 里有每个组件的示例。

目前还没有多行文本框，要等 Blood 先支持（[blood#2249](https://github.com/anomalyco/blood/issues/2249)）。
