# ウィンドウ

ウィンドウの設定は `oxy.Window` に書きます。必須なのは `id` と `title` だけです。

[code]

次の動作には、設定がいりません。

- アプリをもう一度開くと、すでに開いているウィンドウが表示されます。
- ウィンドウは、前と同じ場所に同じ大きさで開きます。Linux では大きさだけが戻ります。

## 別のウィンドウを開く

[code]

すべてのウィンドウが同じ状態を表示し、1 つを変えると、ほかのウィンドウもすぐに変わります。`view` やページも同じものを使い、`id` で見分けます。

| | 見分け方 |
|---|---|
| ネイティブ | `view` の中で `if o.window == "settings" { ... }` |
| Webview | ページの中で `if (oxy.window === "settings")` |

`location.replace("settings.html")` のように、ページを別のファイルへ移すこともできます。最初のウィンドウを閉じると、アプリが終わります。

## 自作のタイトルバー

`title_bar: false` で、OS のタイトルバーが消えます。移動、サイズ変更、画面端へのスナップは、そのまま使えます。ウィンドウを動かす部分に印を付け、ボタンから `oxy.desktop.minimize`、`toggle_maximize`、`close` を呼びます。

[code]

ネイティブアプリでは、`.style` ファイルの `app-region: drag` が同じ働きをします。

## 透明なウィンドウ

`transparent: true` にすると、アプリが背景を描いていないところから、ウィンドウの後ろが見えます。

Linux のネイティブアプリでは、この 2 つはまだ使えません。Blood の `ui` パッケージに、Linux でウィンドウを変更する方法がないためです。両方の例が [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar) にあります。
