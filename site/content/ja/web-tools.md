# Vite、React、TypeScript を使う

Oxy は出力された結果を読み込むだけなので、どんな Web ツールとも組み合わせられます。ツールには専用のフォルダーがあり、コマンド、エディターの設定、パッケージはいつもどおりに使えます。

[code]

## 設定する

[Node.js](https://nodejs.org) が必要です。`oxy create` を実行し、Webview を選んでからフレームワークを選びます。Oxy は [Vite](https://vite.dev/) からテンプレートを取り、状態とメッセージを使う小さなアプリを入れて、パッケージをインストールします。`oxy create my-app --vite react-ts` なら、質問なしで同じことができます。テンプレートの名前は次のとおりです。

| Framework | TypeScript | JavaScript |
|---|---|---|
| React | `react-ts` | `react` |
| React + React Compiler | `react-compiler-ts` | `react-compiler` |
| Vue | `vue-ts` | `vue` |
| Svelte | `svelte-ts` | `svelte` |
| Solid | `solid-ts` | `solid` |
| Preact | `preact-ts` | `preact` |
| Lit | `lit-ts` | `lit` |
| Qwik | `qwik-ts` | `qwik` |
| フレームワークなし | `vanilla-ts` | `vanilla` |

ツールのコマンドは `src-oxy/oxy.json` にあります。

[code]

パスは `src-oxy/` から始まり、コマンドは `src-webview/` で実行されます。これで `oxy dev` が Vite を起動してページを表示し、ファイルを保存するとページも変わります。`oxy build` は `build` のコマンドを実行し、`page` のフォルダーをアプリにまとめます。

ほかのツールを使うときは、ファイルを `src-webview/` に置いて、このコマンドを書き換えます。

## 今あるページに Oxy を加える

Web プロジェクトのフォルダーで `oxy init` を実行すると、`src-oxy/` フォルダーが一つ増えます。ほかのファイルは変わりません。

[code]

`package.json` を読んで、Web ツール、そのコマンド、パッケージマネージャーを調べ、`src-oxy/oxy.json` に書きます。対応しているのは Vite、SvelteKit、Next.js、Nuxt、Astro、Angular、Create React App、Vue CLI です。プロジェクトによってはポートやフォルダーが違うので、表示された内容を確かめてください。

これで、ページから `oxy` を使えます。使い方は[Web ページを表示する](webview.md)にあります。ふつうのブラウザーには `oxy` がないので、そこでも動かすページでは、先に `if (window.oxy)` で確かめます。

アプリには Web サーバーがありません。Next.js や SvelteKit のようにサーバーも作るツールでは、ページをファイルとして書き出すように設定します。

## Blood から型を作る

`types` にファイル名を書くと、`oxy` が状態とメッセージの TypeScript の型をそこに書き出します。たとえば、この Blood のコードは

[code]

次の型になります。

[code]

これで、エディターがすべてのフィールドとメッセージを認識します。`build` で先に `tsc` を実行すると、間違ったメッセージがあるときにビルドが止まります。

[code]

## React で状態を使う

[code]

新しいアプリでは、これが `src/App.tsx` に入っています。ほかのフレームワークにも、それぞれの書き方で同じものがあります。コンポーネントでは `useOxyState()` を呼び、`oxy.send({ Toggle: task.id })` でメッセージを送ります。テストも含めたアプリ全体は [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react) にあります。
