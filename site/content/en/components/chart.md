# Chart

Numbers as bars, lines, areas or a pie.

![Bars for two kinds of visitors, and the numbers of one month](pictures/chart.png)

```blood
o.chart(["January", "February", "March", "April", "May"], [
    o.series("Web", [186.0, 305.0, 237.0, 73.0, 209.0]),
    o.series("App", [80.0, 200.0, 120.0, 190.0, 130.0]),
], .{ ariaLabel: "Visitors" })
```

The first argument has a label for each group of numbers, and each `series` has a name and its numbers. The mouse shows the numbers of the label that it is on, and a screen reader reads all of them.

## Stacked

![The same numbers on top of one another](pictures/chart-stacked.png)

```blood
o.chart(["January", "February", "March", "April", "May"], [
    o.series("Web", [186.0, 305.0, 237.0, 73.0, 209.0]),
    o.series("App", [80.0, 200.0, 120.0, 190.0, 130.0]),
], .{ variant: "stacked", ariaLabel: "Visitors" })
```

## Lines and areas

![A chart with two lines](pictures/chart-line.png)

```blood
o.chart(["January", "February", "March", "April", "May"], [
    o.series("Web", [186.0, 305.0, 237.0, 73.0, 209.0]),
    o.series("App", [80.0, 200.0, 120.0, 190.0, 130.0]),
], .{ type: "line", ariaLabel: "Visitors" })
```

![The same chart with filled areas](pictures/chart-area.png)

```blood
o.chart(["January", "February", "March", "April", "May"], [
    o.series("Web", [186.0, 305.0, 237.0, 73.0, 209.0]),
    o.series("App", [80.0, 200.0, 120.0, 190.0, 130.0]),
], .{ type: "area", ariaLabel: "Visitors" })
```

## Pie and donut

Each slice is a series with one number, so there are no labels.

![A donut with three parts](pictures/chart-donut.png)

```blood
o.chart([], [
    o.series("Windows", [62.0]),
    o.series("Linux", [28.0]),
    o.series("Other", [10.0]),
], .{ type: "pie", variant: "donut", ariaLabel: "Systems" }, .Some(percent))
```

The last argument is a function in your app that writes the numbers. Without one, people see them as they are:

```blood
fn percent(n: f32) -> str { "${n.to_i64()} %" }
```

## A number that is missing

Write `std.f32.NAN` for it. A bar is then left out, and a line has a gap.

## What it takes

| Name | What it does |
|---|---|
| `labels` | the text for each group of numbers. A pie has none |
| `series` | an `o.series` for each color: a name, its numbers, and a `color` when you want another one |
| `type` | `bar`, `line`, `area` or `pie`. It is `bar` when you leave it out |
| `variant` | `stacked` for bars, and `donut` for a pie |
| `format` | a function that writes the numbers |
| `ariaLabel` | what the chart is about |

## Its look

| Part | What it is |
|---|---|
| `.oxy-chart` | everything. `height` is 240, `color` is for the words, and `border-color` for the lines behind |
| `.oxy-series-1` to `.oxy-series-8` | the `color` of each series, in their order |
| `.oxy-chart-part:hover` | the part of the chart under the mouse |
