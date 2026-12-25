# Checkbox

はいかいいえで答えるものです。横の文字をクリックしても切り替わります。

![オンのチェックボックスと、オフのチェックボックス](pictures/checkbox.png)

[code]

## 説明を付ける

最後の引数は 2 行目の文字で、`variant: "card"` を付けると両方が枠で囲まれます。

![2 行目のある 2 つのチェックボックス。片方は枠付き](pictures/checkbox-card.png)

[code]

## 無効にする

![変更できないチェックボックス](pictures/checkbox-off.png)

[code]

## 文字を付けない

表の中では、何についてのものかは行を見れば分かります。`input` は四角だけのもので、`ariaLabel` が必要です。

![四角だけ](pictures/checkbox-alone.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `text` | 横に表示する文字。最初の引数です |
| `checked` | オンかどうか |
| `onClick` | クリックのたびに送るメッセージ。`update` で値を反転します |
| `variant` | `card` を指定すると枠で囲みます |
| `help` | 2 行目の文字。最後の引数です |
| `disabled` | 無効にします |

## キーボード

| キー | 動作 |
|---|---|
| Space, Enter | オンとオフを切り替えます |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-choice` | 四角と文字をまとめた部分 (`:checked` も使えます) |
| `input[type=checkbox]` | 四角 (`:checked` も使えます) |
