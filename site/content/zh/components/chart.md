# Chart

用柱状图、折线图、面积图或饼图显示数字。

![两类访问者的柱状图，以及其中一个月的数字](pictures/chart.png)

[code]

第一个参数是每组数字的标签，每个 `series` 有一个名称和它的数字。鼠标停在哪个标签上方，就显示那一组的数字；屏幕阅读器会读出全部数字。

## 堆叠

![同样的数字叠在一起](pictures/chart-stacked.png)

[code]

## 折线和面积

![有两条线的图表](pictures/chart-line.png)

[code]

![同一个图表，区域填充了颜色](pictures/chart-area.png)

[code]

## 饼图和环形图

每一块是一个只有一个数字的系列，所以没有标签。

![分成三部分的环形图](pictures/chart-donut.png)

[code]

最后一个参数是你应用里的一个函数，用来格式化数字。不写的话，显示的就是原来的数字：

[code]

## 缺少的数字

缺少的数字写成 `std.f32.NAN`。对应的柱子会被省略，折线会在那里断开。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `labels` | 每组数字的文字。饼图没有 |
| `series` | 每种颜色对应一个 `o.series`：名称、数字，想换颜色时再加 `color` |
| `type` | `bar`、`line`、`area` 或 `pie`。不写时是 `bar` |
| `variant` | 柱状图用 `stacked`，饼图用 `donut` |
| `format` | 格式化数字的函数 |
| `ariaLabel` | 图表的主题 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-chart` | 整个图表。`height` 是 240，`color` 用于文字，`border-color` 用于背后的线 |
| `.oxy-series-1` 到 `.oxy-series-8` | 每个系列的 `color`，按系列的顺序使用 |
| `.oxy-chart-part:hover` | 鼠标下方的那部分图表 |
