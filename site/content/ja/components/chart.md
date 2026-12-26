# Chart

数値を棒、線、面、円で表します。

![2 種類の訪問者の棒グラフと、ある月の数値](pictures/chart.png)

[code]

最初の引数は数値のまとまりごとのラベルで、各 `series` には名前と数値があります。マウスを置くと、その下のラベルの数値が表示されます。スクリーンリーダーはすべての数値を読み上げます。

## 積み上げ

![同じ数値を積み上げたもの](pictures/chart-stacked.png)

[code]

## 線と面

![線が 2 本のグラフ](pictures/chart-line.png)

[code]

![同じグラフで面を塗ったもの](pictures/chart-area.png)

[code]

## 円グラフとドーナツグラフ

1 切れが数値を 1 つ持つ系列なので、ラベルはありません。

![3 つに分かれたドーナツグラフ](pictures/chart-donut.png)

[code]

最後の引数は、数値を文字にするアプリ側の関数です。省くと数値がそのまま表示されます。

[code]

## 値がないとき

その値には `std.f32.NAN` を書きます。棒は描かれず、線は途切れます。

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `labels` | 数値のまとまりごとの文字。円グラフにはありません |
| `series` | 色ごとの `o.series`。名前と数値を持ち、別の色にしたいときは `color` も指定します |
| `type` | `bar`、`line`、`area`、`pie`。省くと `bar` です |
| `variant` | 棒グラフの `stacked` と、円グラフの `donut` |
| `format` | 数値を文字にする関数 |
| `ariaLabel` | グラフが何を表すか |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-chart` | 全体。`height` は 240、`color` は文字の色、`border-color` は背景の線の色です |
| `.oxy-series-1` から `.oxy-series-8` | 各系列の `color`。順に対応します |
| `.oxy-chart-part:hover` | マウスの下にあるグラフの部分 |
