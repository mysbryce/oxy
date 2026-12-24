# プラグイン

プラグインは、アプリに関数を追加する Blood パッケージです。Oxy を知っている必要はなく、どの Blood パッケージもプラグインになります。

## 追加する

環境変数の `Env` のように、プラグインが必要とする権限を書きます。許可した以上の権限を必要とするプラグインは、Blood が拒否します。

[code]

webview アプリでは、`src-oxy/` で実行します。

## 使う

`update` から呼ぶか、`serve` を使うページに許す関数を 1 つずつ書きます。書いていない関数は、ページから呼べません。

[code]

このコードを含む関数には、プラグインに必要なもの (ここでは `needs { std.sys.Env }`) を書き、`main` が `std.sys.SystemEnv` を渡します。アプリ全体は [examples/plugin](https://github.com/mysbryce/oxy/tree/main/examples/plugin) にあります。

## 信頼する前に

- `websites` が制限するのはページだけで、プラグインは制限しません。`Net` の権限を持つプラグインは、どの Web サイトにもつながります。
- `--allow-ffi` が必要なプラグインには C のコードが入っていて、どの権限でも制限できません。作者を信頼できるときだけ追加してください。
- 上の例のように、コミットを正確に指定してください。あとから誰かがプラグインを変えても、影響を受けません。

## 作る

[oxy-plugin-example](https://github.com/mysbryce/oxy-plugin-example) をコピーして、関数を書き換えてください。
