# Navigation menu

アプリの主な行き先を横に並べたものです。一部は、リンクのあるパネルを開きます。

![3 つのリンクがある、開いたパネル](pictures/navigation-menu.png)

[code]

`o.navigation_item` はパネルを開き、ボタンはすぐに行き先に移ります。パネルが開いている間は、マウスを隣の名前に動かすだけで、そのパネルが開きます。

## 指定できるもの

| 部分 | 受け取るもの |
|---|---|
| `navigation_menu` | 項目のリスト |
| `navigation_item` | 文字と、パネル内のリンク |
| `navigation_link` | 見出し、その説明の 1 行、そして `onClick` |

リンクをクリックするとパネルは閉じます。行き先の多いアプリのページには、すべてを一度に表示できる[サイドバー](sidebar.md)が向いています。

## キーボード

| キー | 動作 |
|---|---|
| Enter, Space | パネルを開きます。リンクならその先に移ります |
| Up, Down | リンクの間を移動します |
| Left, Right | 前または次のパネルを開きます |
| Escape | パネルを閉じます |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-navigation` | 横の並び全体 |
| `.oxy-navigation-panel` | 項目の下に開くもの |
| `.oxy-navigation-link` | 2 行のリンク |
