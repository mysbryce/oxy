# Oxy をインストールする

Oxy は `oxy` というコマンド 1 つと、アプリが自動でダウンロードするいくつかの Blood パッケージからできています。Blood と C コンパイラーが必要です。

> [!WARNING]
> Blood はプレアルファの初期段階で、頻繁に変わります。Oxy が動くのはバージョン 0.0.25 です。必ずこのバージョンを使ってください。

## 必要なもの

::: windows
- Windows 10 または 11 (64 ビット)
- Blood 0.0.25。[Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md) の手順でインストールします
- Clang 16 以降と、C++ ワークロードおよび Windows SDK を含む Visual Studio Build Tools

webview アプリが使う WebView2 は、Windows に最初から入っています。
:::
::: linux
- Ubuntu 24.04 か、それに近いシステム
- Blood 0.0.25。[Blood の README](https://github.com/anomalyco/blood#readme) の手順でインストールします
- Clang と、webview の開発用ファイル:

[code]

ネイティブアプリには、別のパッケージと、Vulkan で描画する [wgpu-native](https://github.com/gfx-rs/wgpu-native) のバージョン 29 が必要です。次のように `.a` ファイルだけを使ってください。アプリの一部になるので、使う人がインストールする必要はありません。

[code]

Fedora はまだ使えません。
:::
::: macos
Oxy はまだ macOS で動きません。ページには WKWebView、ネイティブアプリには Metal を使って対応する予定です。
:::

## コマンドを用意する

[最新のリリース](https://github.com/mysbryce/oxy/releases/latest)から `oxy` をダウンロードし、`blood` と同じフォルダーに置きます。このフォルダーには、すでに `PATH` が通っています。

::: windows
[code]
:::
::: linux
[code]
:::

ソースからビルドすることもできます。Linux では `.exe` を付けません。

[code]

## 動作を確かめる

`oxy doctor` は、上の一覧がそろっているかを調べ、足りないものの入れ方を表示します。

[code]

カウンターのある小さなウィンドウが開きます。初回は Blood がすべてをビルドするので、時間がかかります。

## 動かないとき

| 表示される内容 | 対処 |
|---|---|
| `refused external package "ui"` | Visual Studio が `Program Files` の外にあります。Visual Studio の Developer PowerShell を使ってください。 |
| `There is no package.blood here` | 先にアプリのフォルダーへ移動してください。 |
| アプリに `libwebkitgtk` が必要と出る | 上の一覧にあるパッケージをインストールしてください。 |
| Blood が `clang`、リンカー、ヘッダーのエラーで止まる | `oxy doctor` を実行してください。足りないものが分かります。 |
