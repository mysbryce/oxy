# Data table

見出しで並べ替えられる[表](table.md)です。

![名前順に並んだ 3 つのファイル](pictures/data-table.png)

[code]

表は自分では何も並べ替えません。`onChange` には、クリックされた見出しの `key` が届きます。`name` のような形式で、大きいものが先になるときは `-name` です。アプリはそれに合わせて行を並べ替えます。行がデータベースから来ていて、一部しか手元にない場合も、この方法で対応できます。

## 選べる行

`checked` は行を選択中にします。最初の列に文字のない[チェックボックス](checkbox.md)を置くと、複数の行を選べます。

![各行にチェックボックスのある表](pictures/data-table-choose.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `columns` | 列ごとの `title` と、`key`、`width`、`textAlign`。並べ替えられるのは `key` のある列だけです |
| `rows` | 行ごとの `o.tr`。列ごとに `o.td` を持ちます |
| `value` | 今の並び順の `key`。逆順なら前に `-` が付きます |
| `onChange` | 次の並び順を受け取ります |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-data-table` | 表 |
| `.oxy-sort` | 並べ替えられる見出し (`:checked` も使えます) |
| `tr:checked` | 選ばれた行 |
