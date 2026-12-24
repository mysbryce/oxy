# ネイティブのウィンドウにスタイルを付ける

`.style` ファイルには、要素の見た目を書きます。書き方は CSS と同じで、デスクトップアプリに必要な部分だけに対応しています。`oxy` は、アプリのフォルダーにある `.style` ファイルをすべて読み込みます。

[code]

間違いがあると `oxy dev` と `oxy build` は止まり、何行目かを表示します。

## セレクター

| 書き方 | 対象 |
|---|---|
| `button`, `.card`, `#save` | タグ、クラス、id |
| `[variant=outline]`, `[type=...]`, `[role=...]`, `[size=...]`, `[side=...]`, `[orientation=...]` | props |
| `:hover`, `:active`, `:checked`, `:disabled` | 状態 |
| `:first-child`, `:last-child` | 親の中で最初または最後の要素 |
| `.card p`, `.card > p` | 内側すべて、直接の子だけ |
| `h1, h2` | 両方 |

`body` はウィンドウを指します。

## プロパティ

| 用途 | 名前 |
|---|---|
| 配置 | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow` |
| 大きさ | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height` |
| 見た目 | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| テキスト | `font-family`, `font-size`, `font-weight`, `text-align` |
| ウィンドウ | `app-region: drag` (ドラッグでウィンドウを動かせる部分) |

大きさの単位は `px` です。`width` と `height` では、`100%` は空いている幅や高さのすべて、`fit-content` は内容に必要な分だけになります。`padding` と `border-radius` には 1 つから 4 つの値を書けます。`padding-left` や `border-top-left-radius` のように、辺や角ごとの名前もあります。`overflow` は、`auto` でスクロールし、`hidden` で収まらない部分を切り取ります。色は、16 進数、`rgb()`、`hsl()`、`oklch()`、色名など、CSS にあるどの書き方でもかまいません。

## 優先順位

いちばん弱いのが Oxy のテーマ、次がアプリのスタイルファイル、いちばん強いのが要素自身の props です。要素に `.background("red")` と書けば、必ず赤になります。

## フォント

フォントファイルをアプリのフォルダーに置き、名前を 1 回だけ宣言します。`oxy build` が一緒にまとめます。

[code]

`monospace` は、OS のコード用フォントです。`font-family` がなければ、OS の標準フォントになります。

## システムが決めるもの

フォーカスのあるコントロールを囲む枠は、文字と同じ色になります。空のテキスト入力欄に `placeholder` がなければ、その名前が表示されます。
