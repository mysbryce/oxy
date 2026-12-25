# Input

1 行の文字を入力する欄です。

![プレースホルダーのある空の入力欄と、文字の入った入力欄](pictures/input.png)

[code]

文字はアプリが持ちます。`onChange` にはキーを押すたびに新しい文字列が届き、その後、入力欄には `value` の内容が表示されます。そのため、空白を取り除くなど、`update` で文字を変えることもできます。

[code]

## 名前を付ける

プレースホルダーは 1 文字目を入力すると消えるので、どの入力欄にも名前が必要です。[フィールド](field.md)は名前を上に表示します。`ariaLabel` はスクリーンリーダー向けだけの名前です。

![名前と、その下の入力欄](pictures/input-field.png)

[code]

## 無効にする

![変更できない入力欄](pictures/input-off.png)

[code]

## ほかの type

| 種類 | 内容 |
|---|---|
| `text` | このページの入力欄。type を書かない場合もこれです |
| `number` | 数値の入力欄。[数値入力](number-input.md)にはボタンも付きます |
| `checkbox` | [チェックボックス](checkbox.md)。`role: "switch"` を付けると[スイッチ](switch.md)になります |
| `radio` | [ラジオグループ](radio-group.md)のボタン 1 つ |
| `range` | [スライダー](slider.md) |

複数行の入力欄はまだありません。先に Blood の対応が必要です ([blood#2249](https://github.com/anomalyco/blood/issues/2249))。

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 入力欄の文字 |
| `onChange` | 新しい文字列を受け取ります。ないと、文字を表示するだけです |
| `placeholder` | 空の間に薄く表示する文字 |
| `ariaLabel` | ほかに名前がない場合の、スクリーンリーダー向けの名前 |
| `variant` | `danger` は赤い枠を描きます |
| `disabled` | 無効にします |

## 見た目

[code]
