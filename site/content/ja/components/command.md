# Command

アプリでできることすべての一覧と、その上の検索欄です。

![検索欄と、その下の 3 行](pictures/command.png)

[code]

Oxy は、検索した文字を含まない行を除きます。`onChange` には、選ばれた行の `value` が届きます。

## ウィンドウの手前に表示する

多くのアプリは、Ctrl+K などのショートカットで[ダイアログ](dialog.md)に表示します。

![同じ一覧をダイアログに表示したもの](pictures/command-dialog.png)

[code]

ショートカットは[システムの機能](../desktop.md)で用意します。フォームで長いリストから値を 1 つ選ぶには、[コンボボックス](combobox.md)を使います。

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `query` | 検索欄の文字 |
| `options` | 検索できるものすべて |
| `onQuery` | 検索のメッセージ |
| `placeholder` | 空の検索欄の表示: `Search` |
| `none` | 該当がないときの表示: `Nothing found` |
| `onChange` | 選ばれた行の `value` を受け取ります |

## キーボード

| キー | 動作 |
|---|---|
| Tab | 検索欄から行に移ります |
| Enter, Space | 行を選びます |

## 見た目

| 部分 | 内容 |
|---|---|
| `.oxy-command` | 検索欄とリストの全体 |
| `.oxy-options` | リスト |
