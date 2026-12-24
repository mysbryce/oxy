# コンポーネント

ネイティブアプリには、約 40 種類のコンポーネントがあります。キーボードとスクリーンリーダーに対応していて、スタイルを書かなくても見た目が整います。

## ボタン

![ボタン、トグル、メニュー](pictures/actions.png)

[code]

`variant` には `secondary`、`outline`、`ghost`、`danger`、`link` があります。`button_group` は複数のボタンをつなげます。

## フォーム

![カレンダーとスライダーのあるフォーム](pictures/forms.png)

[code]

`input` は、テキスト入力欄、`checkbox`、スイッチ (`role: "switch"`)、スライダー (`type: "range"`) になります。`field` は、コントロールの上に名前を、下に説明やエラーを表示します。

`onChange` を付けた要素には、その中でクリックされたものの `value` が届きます。そのため、リスト、ラジオボタンのグループ、タブ、メニューは、メッセージ 1 つで足ります。

## コンテンツ

![タブ、表、メッセージ、カード](pictures/content.png)

[code]

ほかに `sidebar`、`breadcrumb`、`pagination`、`accordion`、`avatar`、`empty`、`spinner`、`skeleton`、`hr`、`kbd` があります。

## ウィンドウの手前に出るもの

![ウィンドウの手前に出たダイアログ](pictures/windows.png)

[code]

メニューとポップオーバーは、自動で開閉します。Escape キーで閉じ、メニューの中は矢印キーで移動できます。`o.hover_card` は `o.popover` と同じ 2 つを受け取り、1 つ目にマウスを置いている間だけ 2 つ目を表示します。キーボードでは開けないので、同じ内容をほかの場所でも見られるようにしてください。`side: "right"` を付けると、ダイアログは右側に出ます。どの要素でも、`title: "text"` を付けるとツールチップになります。

## コンポーネント一覧

| 用途 | コンポーネント |
|---|---|
| ボタン | `button`, `button_group`, `toggle`, `toggle_group` |
| フォーム | `field`, `input`, `input_group`, `select`, `combobox`, `radio_group`, `calendar`, `date_picker` |
| ページ | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details` |
| コンテンツ | `card`, `item`, `table`, `badge`, `avatar`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `kbd`, `code`, `a`, `i` |
| ウィンドウの手前 | `dialog`, `menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` は記号を表示します。`command` は、操作の一覧が付いた検索欄です。

## 見た目を変える

どのコンポーネントにも、`oxy-` で始まるクラスがあります。`.style` ファイルで見た目を変えたり、独自の variant を追加したりできます。

[code]

## 記号

`o.i("star")` は記号を表示します。`.child(o.i("star"))` と書くとボタンの中に入ります。使える名前は次のとおりです。

[code]

## 自分で作る

コンポーネントは、要素を返す関数です。

[code]

`blood map --sig 'oxy.native.*'` で、すべてのコンポーネントと引数を一覧できます。それぞれの実例は [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) にあります。

複数行のテキスト入力欄と画像の要素は、まだありません。
