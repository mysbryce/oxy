# Button

クリックするか、フォーカスがある状態で Enter か Space を押すと、何かを実行します。

![6 つの variant のボタン](pictures/button.png)

[code]

variant のないボタンがいちばん目立ちます。そのため、1 つの場所につき 1 回だけ、ユーザーがいちばんやりたいことに使ってください。

## サイズ

![小、標準、大のボタン](pictures/button-size.png)

[code]

## 記号を付ける

![文字の後、文字の前、記号だけのボタン](pictures/button-symbol.png)

[code]

子要素は、ボタン自体の文字の後に並びます。記号を先にするには、その文字を空にして、言葉を `span` として追加します。記号だけのボタンには `ariaLabel` が必要です。ないと、スクリーンリーダーが読み上げるものがありません。

## 無効と処理中

![無効なボタンと、スピナーの付いたボタン](pictures/button-off.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `text` | ボタンの文字。最初の引数です |
| `onClick` | `update` に送るメッセージ。ないとボタンは押せません。ただし[フォーム](form.md)の中では押せます |
| `variant` | `secondary`、`outline`、`ghost`、`danger`、`link` |
| `size` | `small`、`large`、または正方形にする `icon` |
| `disabled` | `true` にすると薄く表示され、クリックもキーも受け付けません |
| `title` | [ツールチップ](tooltip.md) |
| `value` | 外側の `onChange` が受け取る値。[トグルグループ](toggle-group.md)と同じです |

## 見た目

variant はスタイルファイルが参照する名前にすぎないので、アプリで好きなだけ増やせます。

[code]
