# Button group

関連するボタンを 1 つにつなげます。

![保存ボタンと、その横のメニュー](pictures/button-group.png)

[code]

## 1 つを選ぶ

`value` を付けると、どのボタンが選ばれているかが表示され、`onChange` には次に選ばれたものが届きます。区切り線が要らなければ、[トグルグループ](toggle-group.md)でも同じことができます。

![年、月、日が 1 つになっていて、月が選ばれている](pictures/button-group-value.png)

[code]

## 入力欄を入れる

文字、[入力欄](input.md)、[セレクト](select.md)、[メニュー](menu.md)も中に入れられます。入力欄のあるグループは、空いている幅いっぱいに広がります。

![文字、入力欄、ボタンが 1 つになっている](pictures/button-group-field.png)

[code]

## 縦に並べる

![プラスの下にマイナス](pictures/button-group-vertical.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 選ばれているボタンの `value` |
| `onChange` | 次に選ばれたものの `value` を受け取ります |
| `orientation` | `vertical` でボタンを縦に並べます |
| `variant` | `outline` にすると、グループの周りとボタンの間に線が付きます。省くと、最初のボタンの variant になります |
| `size` | `small` か `large`。中のすべてに効きます |
| `disabled` | 中のすべてを無効にします |

## 見た目

[code]
