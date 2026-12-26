# Avatar

人を表すものです。名前の頭文字か画像を、円の中に表示します。

![頭文字の 3 つのサイズと、画像の 1 つ](pictures/avatar.png)

[code]

画像がある場合、スクリーンリーダーは文字を読み上げます。`alt` があれば、そちらを読み上げます。

## 複数の人

`avatar_group` は、アバターを重ねて並べます。最後の 1 つは数字にもできます。

![重なり合う 4 つの円](pictures/avatar-group.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `letters` | 最初の引数 |
| `src` | アプリのフォルダーにある画像。[画像](image.md)と同じです |
| `size` | `small` か `large` |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-avatar` | 円。四角にするには `border-radius` を設定します |
| `.oxy-avatar-group` | 横の並び全体 |
| `.oxy-avatar-place` | 並びの中で 1 つ分が占める場所。円より狭くなっています |
