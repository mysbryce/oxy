# Input group

入力欄と、記号、単位、ボタンなどの付属品を 1 つの枠で囲みます。

![記号の付いた検索欄と、先頭部分の付いたアドレス欄](pictures/input-group.png)

[code]

画面に並ぶ順に書いてください。`addon` は独自の背景を持つ部分で、両端のどちらかに置きます。

## ボタンやメニューを付ける

![端にボタンが付いた入力欄と、メニューが付いた入力欄](pictures/input-group-button.png)

[code]

## サイズ

![小、標準、大のグループ](pictures/input-group-size.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `size` | `small` か `large` |
| `variant` | `danger` は赤い枠を描きます。誤りのある[フィールド](field.md)が設定します |
| `disabled` | 中のすべてを無効にします |

中には、[入力欄](input.md)、[セレクト](select.md)、[ボタン](button.md)、[メニュー](menu.md)、`span`、[キー](kbd.md)、[記号](symbol.md)、`addon` を入れられます。

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-input-group` | 枠とその中身 |
| `.oxy-addon` | 独自の背景を持つ端の部分 |
| `.oxy-input-group > button` | 中のボタン |
