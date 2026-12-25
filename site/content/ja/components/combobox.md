# Combobox

長いリスト向けの、検索欄の付いた[セレクト](select.md)です。

![開いたリストと、その上の検索欄](pictures/combobox.png)

[code]

アプリは 2 つの文字列を持ちます。`s.font` は選ばれた選択肢、`s.query` は検索欄に入力された文字です。Oxy は、その文字を含まない選択肢を除きます。何かが選ばれたら検索欄を空にして、次に開いたときにリスト全体が表示されるようにしてください。

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `value` | 選ばれた選択肢の `value` か `""` |
| `query` | 検索欄の文字 |
| `options` | リスト全体。`option` を 1 つずつ並べます |
| `onQuery` | 検索のメッセージ |
| `placeholder` | 何も選ばれていない間の表示: `Choose` |
| `none` | 該当がないときの表示: `Nothing found` |
| `onChange` | 次に選ばれた選択肢の `value` を受け取ります |

## キーボード

| キー | 動作 |
|---|---|
| Enter, Space | 開いて、検索欄にフォーカスを移します |
| Tab | 検索欄から選択肢に移ります |
| Escape | 閉じます |

## 見た目

| 部分 | 内容 |
|---|---|
| `button[variant=outline]` | 閉じた状態 |
| `.oxy-popover` | パネル |
| `.oxy-command`, `.oxy-options` | 検索欄とリストの全体と、リスト |
