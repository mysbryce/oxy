# Toggle group

左、中央、右のように、常にどれか 1 つが押されているボタンの並びです。

![左、中央、右のうち、左が選ばれている](pictures/toggle-group.png)

[code]

グループ全体で、メッセージは 1 つで足ります。押されたボタンの `value` が届くので、この例の `Side` は `Side(str)` です。

## 記号を付ける

![3 つの記号のうち、1 つ目が選ばれている](pictures/toggle-group-symbol.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 押されているボタンの `value` |
| `onChange` | 次に押されたものの `value` を受け取ります |
| `disabled` | グループ全体を無効にします。`toggle` に付けると、そのボタンだけに効きます |

## 見た目

`.oxy-toggle-group` は横の並び全体、`.oxy-toggle` は中の各ボタンです。

[code]
