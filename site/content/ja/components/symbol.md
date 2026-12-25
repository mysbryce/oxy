# Symbol

名前で指定する小さな絵で、周りの文字と同じ大きさです。

![フォルダー、星、ベル](pictures/symbol.png)

[code]

スクリーンリーダーは記号を読み飛ばすので、記号だけのボタンには `ariaLabel` が必要です。

## すべての記号

![すべての記号とその名前](pictures/symbol-all.png)

[code]

これは Windows での見た目です。Linux では Blood が普通の文字で描くので、簡単な形になるものがあります。たとえば `magnifyingglass` は `?` になります。

`chevron.forward` と `chevron.backward` は Oxy 独自のものです。文字が進む方向と、文字が来る方向を指します。[右から左へ](../style.md)進むウィンドウでも同じです。

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `name` | 上の名前のどれか。最初の引数です |
| `fontSize` | 大きさ |
| `color` | 色 |
