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
| 大きさ | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height`, `aspect-ratio` |
| 見た目 | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| テキスト | `font-family`, `font-size`, `font-weight`, `text-align` |
| ウィンドウ | `app-region: drag` (ドラッグでウィンドウを動かせる部分) |

大きさの単位は `px` です。`width` と `height` では、`100%` は空いている幅や高さのすべて、`fit-content` は内容に必要な分だけになります。`padding` と `border-radius` には 1 つから 4 つの値を書けます。`padding-left` や `border-top-left-radius` のように、辺や角ごとの名前もあります。`aspect-ratio: 16 / 9` は、幅から高さを決めます。高さだけに大きさがあるときは、高さから幅を決めます。Blood のコードでは `.aspectRatio(16.0 / 9.0)` のように数値で書きます。画像はその比率に引き伸ばされます。`overflow` は、`auto` でスクロールし、`hidden` で収まらない部分を切り取ります。色は、16 進数、`rgb()`、`hsl()`、`oklch()`、色名など、CSS にあるどの書き方でもかまいません。

## 優先順位

いちばん弱いのが Oxy のテーマ、次がアプリのスタイルファイル、いちばん強いのが要素自身の props です。要素に `.background("red")` と書けば、必ず赤になります。

## フォント

フォントファイルをアプリのフォルダーに置き、名前を 1 回だけ宣言します。`oxy build` が一緒にまとめます。

[code]

`monospace` は、OS のコード用フォントです。`font-family` がなければ、OS の標準フォントになります。

## 右から左へ

アラビア語、ヘブライ語、ペルシア語は右から始まります。最初の要素に `dir: "rtl"` を付けると、ウィンドウ全体が右から始まります。ほかの要素に付けると、その中だけに効きます。

[code]

行、メニュー、スライダー、矢印キー、Oxy のテーマは左右が入れ替わります。自分のスタイルファイルでは、CSS と同じく `left` は左のままです。グラフと `code` は、いつも左から右へ並びます。

> [!WARNING]
> Blood は、まだこれらの言語を正しく表示できません。Windows では文字の順番が逆になります。Linux では、数字やラテン文字が混ざった文と、2 行以上の文で順番が崩れます。Blood が直るまで ([blood#2076](https://github.com/anomalyco/blood/issues/2076)、[blood#2487](https://github.com/anomalyco/blood/issues/2487))、使えるのはレイアウトだけです。

## システムが決めるもの

フォーカスのあるコントロールを囲む枠は、文字と同じ色になります。空のテキスト入力欄に `placeholder` がなければ、その名前が表示されます。
