# 组件

原生应用有 50 多个组件，从按钮到图表。它们支持键盘和屏幕阅读器，不写任何样式也很好看。

每个组件都有自己的页面，里面有图片、示例和它接收的内容。组件就是 `o` 的一个函数，能放元素的地方都能放它：

[code]

带有 `onChange` 的元素会收到其中被点击项的 `value`。因此列表、单选按钮组、标签页和菜单都只需要一条消息。

## 按钮

- [Button](components/button.md)
- [Button group](components/button-group.md)
- [Toggle](components/toggle.md)
- [Toggle group](components/toggle-group.md)

## 表单

- [Form](components/form.md)
- [Field](components/field.md)
- [Input](components/input.md)
- [Input group](components/input-group.md)
- [Number input](components/number-input.md)
- [Input OTP](components/input-otp.md)
- [Checkbox](components/checkbox.md)
- [Switch](components/switch.md)
- [Radio group](components/radio-group.md)
- [Select](components/select.md)
- [Combobox](components/combobox.md)
- [Slider](components/slider.md)
- [Calendar](components/calendar.md)
- [Date picker](components/date-picker.md)

目前还没有多行文本框，要等 Blood 先支持（[blood#2249](https://github.com/anomalyco/blood/issues/2249)）。

## 页面

- [Tabs](components/tabs.md)
- [Sidebar](components/sidebar.md)
- [Breadcrumb](components/breadcrumb.md)
- [Pagination](components/pagination.md)
- [Navigation menu](components/navigation-menu.md)
- [Accordion](components/accordion.md)
- [Carousel](components/carousel.md)
- [Resizable](components/resizable.md)

## 内容

- [Card](components/card.md)
- [Item](components/item.md)
- [Log](components/log.md)
- [Table](components/table.md)
- [Data table](components/data-table.md)
- [Badge](components/badge.md)
- [Avatar](components/avatar.md)
- [Chart](components/chart.md)
- [Image](components/image.md)
- [Alert](components/alert.md)
- [Empty](components/empty.md)
- [Progress](components/progress.md)
- [Spinner](components/spinner.md)
- [Skeleton](components/skeleton.md)
- [Separator](components/separator.md)
- [Kbd](components/kbd.md)
- [Link](components/link.md)
- [Symbol](components/symbol.md)

## 窗口前面的内容

- [Dialog](components/dialog.md)
- [Alert dialog](components/alert-dialog.md)
- [Drawer](components/drawer.md)
- [Menu](components/menu.md)
- [Context menu](components/context-menu.md)
- [Menubar](components/menubar.md)
- [Popover](components/popover.md)
- [Hover card](components/hover-card.md)
- [Tooltip](components/tooltip.md)
- [Toast](components/toast.md)
- [Command](components/command.md)

## 改变外观

组件由你也在用的那些元素组成，外观则是 Oxy 自己的样式文件里的规则。你的规则优先级更高，所以什么都可以改。

只改一处时，用属性，或者在后面接上同名的调用。对菜单和弹出层来说，它们作用于打开的面板：

[code]

要改整个应用，就在 `.style` 文件里写规则。每个组件都有一个以 `oxy-` 开头的类，它的页面会说明是哪一个。`variant` 和 `size` 可以用任何名字：

[code]

[样式](style.md)里有规则能写的全部内容，[component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) 里有 Oxy 的全部规则，可以查看，也可以复制。

## 自己写组件

组件就是返回元素的函数：

[code]

`blood map --sig 'oxy.native.*'` 会列出所有组件和它们接收的参数，[examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) 里有每个组件的示例。
