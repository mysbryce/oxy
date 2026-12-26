# Table

行と列の表です。行を並べ替えられる見出しには、[データテーブル](data-table.md)があります。

![3 列の表](pictures/table.png)

[code]

すべての列は同じ幅です。

## 幅の指定と、文字以外の中身

セルの `width` はそのセルだけに効くので、すべての行に書いてください。文字が空の `td` には `child` を入れられます。

![狭い列があり、各行にラベルがある表](pictures/table-width.png)

[code]

## 長い表

`height` と `overflow: "auto"` を指定したボックスに入れると、スクロールできます。行が何百もあるときは、スタイルファイルに `tr { height: 36px; content-visibility: auto }` を追加すると、Oxy はウィンドウに見えている部分の近くの行だけを描きます。何千行もあるときは、[ページネーション](pagination.md)のほうが速くなります。

## 見た目

[code]
