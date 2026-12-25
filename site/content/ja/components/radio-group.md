# Radio group

いくつかの答えから 1 つを選びます。すべての答えが一度に見えます。

![3 つのサイズのうち、「Medium」が選ばれている](pictures/radio-group.png)

[code]

答えが 5 つほどより多いときは、[セレクト](select.md)のほうが場所を取りません。

## カードにする

![枠と 2 行目がある 2 つのプラン](pictures/radio-group-card.png)

[code]

## 横に並べる

![横に並んだ 3 つの答え](pictures/radio-group-row.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 選ばれた `radio` の `value` |
| `onChange` | 次に選ばれたものの `value` を受け取ります |
| `disabled` | グループ全体を無効にします |

`radio` は、[チェックボックス](checkbox.md)と同じように、`value`、文字、その後に `variant`、`disabled`、2 行目の文字を受け取ります。

## キーボード

| キー | 動作 |
|---|---|
| Tab | 次の答えに移ります |
| Space, Enter | 選びます |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-radio-group` | リスト全体 |
| `.oxy-choice` | 文字を含む 1 つの答え (`:checked` も使えます) |
| `input[type=radio]` | 丸 |
