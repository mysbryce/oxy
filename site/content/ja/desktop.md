# システムの機能を使う

`oxy.desktop` には、ファイル、通知、メニュー、トレイなど、ページやウィンドウだけではできないことがあります。どちらのフロントエンドでも同じ関数を使い、新しく作ったアプリの `update` からすぐに呼べます。

[code]

ほとんどの関数は失敗することがあります。この例の `catch` のように、失敗したときの動作も書いてください。

## 使える関数

| 用途 | 関数 |
|---|---|
| ファイルやフォルダーを選んでもらう | `open_file`, `open_folder`, `save_file` |
| 次の起動まで設定を残す | `save_settings`, `load_settings` |
| パスワードやトークンを暗号化して残す | `save_secret`, `load_secret`, `delete_secret` |
| クリップボード | `write_clipboard`, `read_clipboard` |
| ほかのプログラムで開く | `open_link`, `open_path` |
| どのプログラムからでも効くショートカット | `shortcut`, `remove_shortcut` |
| メニューとトレイ | `set_menu`, `show_menu`, `set_tray` |
| サインインしたときに起動する | `start_with_computer`, `starts_with_computer` |
| 通知とログファイル | `notify`, `log` |
| 自作のタイトルバーのボタン | `minimize`, `toggle_maximize`, `close` |

それぞれの説明は、`blood show oxy.desktop.open_file` のようにして表示できます。

## ファイルを選んでもらう

[code]

選び終わるまで、アプリは待ちます。`.None` は、キャンセルされたという意味です。

## メニュー

メニューは行のリストで、1 行が 1 つのメッセージを送ります。

[code]

`show_menu` は同じ行を受け取り、マウスの位置にメニューを開きます。`set_tray(WINDOW, lines)` は、トレイのアイコンに付けます。チェックマークが変わったら、もう一度呼んでください。

## トレイに残る

`oxy.Window` に `close_to_tray: true` を書くと、ウィンドウを閉じても隠れるだけで、アプリは動き続けます。

[code]

これにはトレイのアイコンが必要です。アイコンがないと、もう一度開く方法がなくなるため、ウィンドウを閉じたときにアプリは終了します。Windows では、アイコンをクリックしてもウィンドウが表示されます。

## Linux での違い

- ショートカットは X11 でだけ使えます。Wayland では許可されていません。
- 秘密情報には、GNOME Keyring や KWallet などのキーリングが必要です。なければ `save_secret` は失敗し、何も保存しません。
- GNOME でトレイのアイコンを出すには、AppIndicator 拡張機能が必要です。Ubuntu には入っています。
- ネイティブアプリは、`close_to_tray` を書いていても、ウィンドウを閉じると終了します。
