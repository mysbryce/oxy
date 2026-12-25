# Number input

数値の入力欄で、両側に値を減らすボタンと増やすボタンがあります。

![マイナスとプラスの間の数値](pictures/number-input.png)

[code]

`onChange` には、`"3"` のように数値が文字列で届きます。ボタンは `min` と `max` で止まります。手で入力した値は、この範囲の外になることも、空の文字列になることもあります。計算に使う前に `update` で確認してください。

[code]

## 刻み幅

![0.5 ずつ変わる重さ](pictures/number-input-step.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 文字列の数値 |
| `onChange` | 新しい数値を文字列で受け取ります |
| `min`, `max` | ボタンが止まる値。ないと、どこまでも進みます |
| `step` | ボタン 1 回で変わる量。省くと 1 です |
| `size`, `variant`, `disabled` | [入力グループ](input-group.md)と同じです |

ボタンと入力欄は `value`、`min`、`max`、`step`、`placeholder`、`ariaLabel` をもとに作られるので、後ろではなく props の中で指定してください。

## キーボード

| キー | 動作 |
|---|---|
| Up, Down | 1 段階増やすか、減らします |

## 見た目

`.oxy-number` クラスの付いた[入力グループ](input-group.md)です。

[code]
