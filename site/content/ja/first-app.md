# 最初のアプリ

数分でカウンターを作り、変更し、テストします。`oxy create` が作るファイルは画面の作り方で変わるので、最初にどちらかを選びます。

| | ネイティブ | Webview |
|---|---|---|
| ウィンドウを書く言語 | Blood | HTML、CSS、JavaScript |
| 描画するもの | Oxy がグラフィックカードで描画 | OS の webview |
| 向いているもの | 小さくて速いツール | すでにあるページや、Web のライブラリを使うもの |
| 動く環境 | Windows | Windows と Linux |

## 作る

[code]

アプリの名前と、画面の作り方を聞かれます。Web ページを選ぶと、フレームワーク、言語、パッケージマネージャーも聞かれます。スクリプトや AI エージェントで使うときは、コマンドに書いておけば何も聞かれません。

[code]

`oxy new` も同じコマンドです。よく変更するのは次のファイルです。すべてのファイルは[アプリのフォルダー構成](structure.md)にあります。

| | ネイティブ | webview |
|---|---|---|
| 状態とメッセージ | `state/state.blood` | `src-oxy/state/state.blood` |
| ウィンドウに表示するもの | `view/view.blood` | `src-webview/index.html` |
| 見た目 | `view/app.style` | `src-webview/style.css` |
| ウィンドウのテスト | `tests/window_tests.blood` | `src-oxy/tests/window_tests.blood` |

## 動かす

[code]

`oxy dev` はアプリを開き、ウィンドウを閉じると終わります。2 回目からは、変わったところだけをビルドします。

## 変更する

どのアプリにも、状態とメッセージ、それに状態を変える `update` があります。1 つ減らすボタンを追加してみましょう。`state/state.blood` にメッセージを追加し、その動作を書きます。

[code]

次に、ウィンドウからこのメッセージを送ります。ネイティブアプリでは、`view/view.blood` に 1 行追加します。

[code]

webview アプリでは、`src-webview/index.html` に次の行を追加します。

[code]

## テストする

テストは本物のウィンドウを開き、人と同じように操作します。次のコードを `tests/window_tests.blood` に追加して、`oxy test` を実行してください。これはネイティブアプリ用です。webview アプリでは、すでにあるテストをコピーして手順を書き換えます。

[code]

## 誰かに渡す

[code]

`release` フォルダーに、アプリとインストーラー、ポータブル版ができます。詳しくは[インストーラーを作る](installers.md)を見てください。

AI エージェントにもアプリの作業を任せられます。コマンドとファイルの説明は `AGENTS.md` にあります。
