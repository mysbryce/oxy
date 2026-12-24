# 绘制原生窗口

原生窗口是一棵元素树。`view` 根据状态生成整棵树，Oxy 用显卡把它画出来，中间没有浏览器。

[code]

## 元素和属性

元素的名字来自 HTML，属性的名字来自 React。先写文字，再写属性，最后写子元素。每个属性也可以写成链式调用，所以下面两行的效果相同：

[code]

| 类别 | 元素 |
|---|---|
| 容器 | `div`, `ul`, `li`, `hr` |
| 文字 | `h1`, `h2`, `h3`, `p`, `span`, `label`, `code`, `kbd`, `a` |
| 控件 | `button`, `input`, `select`, `option` |
| 表格 | `table`, `tr`, `th`, `td` |
| 其他 | `details`, `summary`, `dialog`, `popover`, `progress`，用于图标的 `i`，以及 `canvas` |

由这些元素组成的内容，见[组件](components.md)。

## 事件

事件会发送消息。要接收用户输入或选择的内容，就写一个能带文字的消息名：

[code]

`view` 只读取状态，所以传给元素的文字要加 `.clone()`。

## 列表

用循环生成子元素。给每一个加上 `key`，列表变化时 Oxy 才能分清谁是谁：

[code]

## 自己绘图

[code]

用 `o.canvas(draw, .{ width: 200.0, height: 80.0 }, [])` 显示它。放进列表里的元素会出现在图的前面。

## 屏幕阅读器

控件的名字就是它上面的文字或它的 `label`。只有图标的按钮需要起个名字，例如 `.ariaLabel("Remove Milk")`。测试也用同样的名字查找控件。
