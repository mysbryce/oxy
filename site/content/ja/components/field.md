# Field

コントロールの上に名前を、下に説明やエラーを表示します。

![下に説明がある、名前の入力欄](pictures/field.png)

[code]

この名前はスクリーンリーダーがコントロールの名前として読み上げるので、コントロールに `ariaLabel` は要りません。このドキュメントのどのコントロールでも使え、[グループ](input-group.md)や[日付ピッカー](date-picker.md)にも使えます。

## 誤りがあるとき

4 つ目の引数は誤りの内容です。空の間は何も表示されません。空でなければ、その文字がコントロールの下に赤く表示されます。入力欄、セレクト、[入力グループ](input-group.md)、[数値入力](number-input.md)では、枠も赤くなります。

![赤い枠の入力欄と、下の赤い文字](pictures/field-error.png)

[code]

## コントロールを右側に置く

![右側にスイッチがある設定](pictures/field-horizontal.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `label` | コントロールの上の名前 |
| `control` | [入力欄](input.md)、[セレクト](select.md)、その他のコントロール |
| `help` | 下に表示する説明か `""` |
| `error` | 誤りの内容か `""` |
| `orientation` | `horizontal` でコントロールを右側に置きます |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-field` | フィールド全体 |
| `.oxy-field .oxy-title` | 名前 |
| `.oxy-error` | 誤りの内容 |
| `input[variant=danger]` | 誤りのある入力欄 |
