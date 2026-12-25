# Link

Web のリンクのような見た目です。何をするかは自由です。

![青い文字](pictures/link.png)

[code]

## ページを開く

`oxy.desktop.open_link` は、利用者のブラウザーで Web サイトを開きます。[システムの機能](../desktop.md)の 1 つです。

アプリ内のページに移る場合は、[サイドバー](sidebar.md)と同じように、メッセージで状態を変えます。ボタンが並ぶ中では、`variant: "link"` を付けた[ボタン](button.md)が同じ見た目で、高さもほかのボタンとそろいます。

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `text` | 表示する文字。最初の引数です |
| `onClick` | クリック、Enter、Space で送るメッセージ |
| `title` | [ツールチップ](tooltip.md)。アドレスなど |

## 見た目

[code]
