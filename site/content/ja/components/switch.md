# Switch

オンかオフの設定で、切り替えるとすぐに効きます。

![オンのスイッチと、オフのスイッチ](pictures/switch.png)

[code]

関数の名前は `toggle_switch` です。先に Save を押す必要がある場合は、[チェックボックス](checkbox.md)を使います。

## 説明を付ける

![2 行目があり、枠で囲まれたスイッチ](pictures/switch-card.png)

[code]

## 右側に置く

設定の一覧では、スイッチを行の末尾に置くことがよくあります。[フィールド](field.md)を使うとそうなります。

![右側にスイッチがある設定](pictures/switch-field.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `text` | 横に表示する文字。最初の引数です |
| `checked` | オンかどうか |
| `onClick` | クリックのたびに送るメッセージ |
| `variant` | `card` を指定すると枠で囲みます |
| `help` | 2 行目の文字。最後の引数です |
| `disabled` | 無効にします |

## キーボード

| キー | 動作 |
|---|---|
| Space, Enter | オンとオフを切り替えます |

## 見た目

[code]
