# Drawer

ウィンドウの端から滑り出るパネルで、[ダイアログ](dialog.md)より広い場所が必要なものに使います。

![ウィンドウの右端のパネル](pictures/drawer.png)

[code]

`flexGrow` と `overflow` を指定した部分は、見出しとボタンの間の場所を占め、スクロールできます。

## 別の側から出す

![ウィンドウの下端のパネル](pictures/drawer-bottom.png)

[code]

## 指定できるもの

| 名前 | 役割 |
|---|---|
| `open` | 表示するかどうか |
| `side` | `left`、`right`、`top`、`bottom`。省くと `right` です |
| `size` | `small` か `large`。`left` と `right` で使えます。`width` を指定することもできます |
| `onClose` | Escape キーと外側のクリックで送るメッセージ |
| `ariaLabel` | スクリーンリーダー向けの名前 |

## キーボード

| キー | 動作 |
|---|---|
| Tab | 中のコントロールを順に移動します |
| Escape | `onClose` を送ります |

## 見た目

[code]
