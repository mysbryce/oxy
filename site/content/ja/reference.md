# リファレンス

## oxy コマンド

| コマンド | 動作 |
|---|---|
| `oxy create` | 何を作るかを聞いて、新しいアプリを作ります。`oxy new` も同じコマンドです |
| `oxy create NAME --native` | 質問なしで、`NAME` フォルダーにネイティブアプリを作ります |
| `oxy create NAME --webview` | Web ページを表示するアプリを作ります |
| `oxy create NAME --vite TEMPLATE` | `react-ts` などのテンプレートを使い、Vite でページを作ります |
| `oxy init` | このフォルダーの[Web プロジェクト](web-tools.md#add-oxy-to-a-page-that-you-have)に Oxy を加えます |
| `oxy dev` | ウィンドウが閉じるまでアプリを動かし、ファイルの変更をすぐに表示します |
| `oxy test` | テストを実行します。`oxy test -k NAME` で一部だけ実行できます |
| `oxy build` | リリース版とインストーラーを作ります |
| `oxy build KIND` | 1 種類だけ作ります: `setup`、`msi`、`deb`、`portable`、`folder` |
| `oxy installer` | インストーラーの画面をアプリに取り込み、変更できるようにします |
| `oxy key` | 新しいバージョンに署名する鍵を作ります |
| `oxy doctor` | Oxy に必要なものがそろっているかを調べ、足りないものの入れ方を表示します |
| `oxy --version` | バージョンと、新しいバージョンがあるかどうかを表示します。`oxy create` でも知らせます |

## oxy.json

パスは、このファイルのあるフォルダーを起点とします。

| 名前 | 内容 |
|---|---|
| `title` | ユーザーに見える名前 |
| `publisher` | 作者 |
| `description` | アプリの説明 (1 行) |
| `links` | アプリを開くリンクの先頭部分。例: `my-app` |
| `files` | アプリで開くファイルの拡張子。例: `["note"]` |
| `updates` | 新しいバージョンのアドレス。`oxy key` が表示します |
| `key` | 公開鍵。`oxy key` が表示します |
| `page` | 完成したページのフォルダー |
| `dev` | Web ツールのサーバーを起動するコマンド |
| `devUrl` | そのサーバーのアドレス |
| `build` | 完成したページを作るコマンド |
| `types` | TypeScript の型を書き出すファイル。名前は `.d.ts` で終わります |

最後の 5 つは webview アプリ専用です。

## oxy.Window

| フィールド | 省略時 | 内容 |
|---|---|---|
| `id` | 必須 | アプリのデータフォルダーの名前。`package.blood` の名前と同じにします |
| `title` | 必須 | タイトルバーの文字 |
| `width`, `height` | 800, 600 | 最初に起動したときの大きさ (ポイント) |
| `min_width`, `min_height` | 0, 0 | ウィンドウを縮められる最小の大きさ |
| `resizable` | `true` | `false` にすると、ウィンドウは `width` と `height` の大きさのままです。Linux のネイティブアプリはまだ対応していません |
| `always_on_top` | `false` | `true` にすると、ウィンドウがいつも一番手前にあります。Windows だけです |
| `title_bar` | `true` | `false` で OS のタイトルバーを隠します |
| `transparent` | `false` | ウィンドウの後ろが見えるようにします |
| `color_scheme` | `.System` | [システム](style.md#light-and-dark)に合わせないときは `.Light` か `.Dark` |
| `one_window` | `true` | `false` にすると、アプリをもう一度起動したときに別のウィンドウを開きます |
| `close_to_tray` | `false` | `true` にすると、ウィンドウを閉じてもアプリが[トレイに残ります](desktop.md#stay-in-the-tray) |
| `websites` | なし | ページから接続できる Web サイト |
| `own_scripts_only` | `false` | `true` にすると、ページは[アプリのファイルにあるスクリプト](safety.md#only-your-own-scripts)だけを動かします |
| `zoom` | 1 | [ウィンドウの中身全体](windows.md#make-everything-larger)の表示倍率 |

## 新しい Oxy にする

アプリが使う Oxy のバージョンは、自分で変えるまでそのままです。[Oxy のインストール](install.md)のとおりに新しい `oxy` コマンドをダウンロードし、`package.blood` にある Oxy の `tag` をすべてそのバージョンに書き換えます (例: `tag: "v0.7.15"`)。そのあと、このファイルのフォルダーで次を実行します。

[code]

新しくなった点と、アプリで直すところは [changelog](https://github.com/mysbryce/oxy/blob/main/CHANGELOG.md) にあります (英語)。

## さらに調べる

アプリが使っているバージョンの関数は、すべて Blood で調べられます。

[code]

AI エージェント向けに、このサイト全体を 1 つのファイルにまとめました (英語): [llms-full.txt](../llms-full.txt)
