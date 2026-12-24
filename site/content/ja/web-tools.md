# Vite、React、TypeScript を使う

Oxy は出力された結果を読み込むだけなので、どんな Web ツールとも組み合わせられます。ツールには専用のフォルダーがあり、コマンド、エディターの設定、パッケージはいつもどおりに使えます。

[code]

## 設定する

1. `oxy new my-app --webview` でアプリを作ります。
2. `src-webview/` を消し、`npm create vite@latest src-webview` で同じ名前の Vite プロジェクトを作ります。その中で `npm install` を実行します。
3. ツールのコマンドを `src-oxy/oxy.json` に書きます。

[code]

パスは `src-oxy/` から始まり、コマンドは `src-webview/` で実行されます。これで `oxy dev` が Vite を起動してページを表示し、ファイルを保存するとページも変わります。`oxy build` は `build` のコマンドを実行し、`page` のフォルダーをアプリにまとめます。

## Blood から型を作る

`types` にファイル名を書くと、`oxy` が状態とメッセージの TypeScript の型をそこに書き出します。たとえば、この Blood のコードは

[code]

次の型になります。

[code]

これで、エディターがすべてのフィールドとメッセージを認識します。`build` で先に `tsc` を実行すると、間違ったメッセージがあるときにビルドが止まります。

[code]

## React で状態を使う

[code]

コンポーネントでは `useOxyState()` を呼び、`oxy.send({ Toggle: task.id })` でメッセージを送ります。テストも含めたアプリ全体は [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react) にあります。
