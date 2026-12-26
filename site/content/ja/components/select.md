# Select

開くリストで、多くの答えから 1 つを選びます。

![開いたサイズの一覧](pictures/select.png)

[code]

`onChange` には、選択肢の `value` が届きます。`value` のない選択肢では、その文字が届きます。

## 何も選ばれていないとき

`value` と一致する選択肢がない間は、`placeholder` が表示されます。

![国を尋ねるセレクト](pictures/select-placeholder.png)

[code]

## グループ

`span` はその下の選択肢の見出しになり、`hr` は区切り線になります。

![2 つの見出しと区切り線のあるリスト](pictures/select-group.png)

[code]

長いリストには、検索欄のある[コンボボックス](combobox.md)があります。

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 選ばれた `option` の `value` |
| `onChange` | 次に選ばれたものを受け取ります |
| `placeholder` | 何も選ばれていない間の表示 |
| `disabled` | 無効にします。`option` に付けると、その選択肢だけに効きます |

## キーボード

| キー | 動作 |
|---|---|
| Enter, Space | リストを開いて、選択肢を選びます |
| Up, Down, Home, End | 選択肢の間を移動します |
| Escape | リストを閉じます |

## 見た目

| 部分 | 内容 |
|---|---|
| `select` | 閉じた状態 |
| `.oxy-menu` | リスト。セレクトより狭くなることはありません |
| `option:checked` | 選ばれた選択肢 |
