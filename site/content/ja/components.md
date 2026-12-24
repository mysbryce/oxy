# コンポーネント

ネイティブアプリには、50 種類以上のコンポーネントがあります。キーボードとスクリーンリーダーに対応していて、スタイルを書かなくても見た目が整います。

## ボタン

![ボタン、トグル、メニュー](pictures/actions.png)

[code]

`variant` には `secondary`、`outline`、`ghost`、`danger`、`link` があります。

`button_group` は複数のボタンを 1 つにつなげます。文字、入力欄、メニューも入れられます。`orientation: "vertical"` を付けると縦に並びます。`value` を付けると、同じ値のボタンが選択中として表示されます。

[code]

## フォーム

![カレンダーとスライダーのあるフォーム](pictures/forms.png)

[code]

`field` は、コントロールの上に名前を、下に説明やエラーを表示します。`orientation: "horizontal"` を付けると、コントロールは右側に来ます。スライダーは `type: "range"` の `input` です。

[code]

`variant: "card"` は、チェックボックス、スイッチ、ラジオボタンを枠で囲みます。props の後ろの文字は 2 行目になります。

### グループ

![グループにまとめた入力欄とボタン](pictures/groups.png)

`input_group` は、入力欄とその付属品を 1 つの枠で囲みます。画面に並ぶ順に書いてください。`addon` は独自の背景を持つ部分で、端に置きます。

[code]

`search`、`address`、`email`、`price` は input です。`select` や `menu` も入れられます。グループに `disabled: true` を付けると、中のすべてに効きます。

`onChange` を付けた要素には、その中でクリックされたものの `value` が届きます。そのため、リスト、ラジオボタンのグループ、タブ、メニューは、メッセージ 1 つで足ります。

## コンテンツ

![タブと、人物、ラベル、進捗バーのあるカード](pictures/content.png)

[code]

`data_table` は、見出しをクリックして並べ替えられる `table` です。アプリには `name`、逆順なら `-name` が届くので、行の並べ替えはアプリが行います。

[code]

`rows` の各行は、列の数だけ `o.td` を持つ `o.tr` です。`checked: true` を付けると、選択中の行になります。

### グラフ

![2 種類の果物の棒グラフと、ある月の数値](pictures/charts.png)

[code]

`type` は `bar`、`line`、`area`、`pie` のどれかです。`variant: "stacked"` にすると、同じ月の棒を積み重ねます。円グラフは系列ごとに数値が 1 つだけで、ラベルはありません。

`percent` は、`f32` を受け取って `62 %` のような文字列を返す、アプリ側の関数です。省くと数値がそのまま表示されます。値がないところには `std.f32.NAN` を書きます。

マウスを月の上に置くと、その月の数値が表示されます。スクリーンリーダーはすべての数値を読み上げます。

## パネル

![開いているナビゲーションメニュー、線で分けた 2 つの部分、カルーセル](pictures/panels.png)

[code]

`resizable` の 2 つの部分を分ける線は、マウスで動かせます。次に起動したときも同じ大きさにするには、`onChange` で受け取って保存します。`carousel` は子要素を 1 つずつ表示し、`s.slide` は 1 から始まります。

`navigation_menu` には、アプリの主な行き先を並べます。1 つ開いている間は、マウスか左右の矢印キーで隣に移れます。

## ウィンドウの手前に出るもの

![ウィンドウの手前に出たダイアログ](pictures/windows.png)

[code]

メニューとポップオーバーは、自動で開閉します。Escape キーで閉じ、メニューの中は矢印キーで移動できます。メニューの中の `span` はその下の行の見出しに、`hr` は区切り線になります。どの要素でも、`title: "text"` を付けるとツールチップになります。

- `dialog` には何でも入れられます。`alert_dialog` は答えが必要な質問のためのもので、外側をクリックしても閉じません。
- `drawer` は、`side` で指定した側 (`left`、`right`、`top`、`bottom`) から滑り出ます。`size` は `small` か `large` です。`width` で幅を指定することもできます。
- `menubar` はメニューを横に並べたもので、独自のタイトルバーを持つウィンドウに使います。ほかのウィンドウでは、[システムの機能を使う](desktop.md)にあるシステムのメニューを使えます。
- `context_menu` は `menu` と同じ 2 つを受け取り、1 つ目を右クリックした場所に開きます。
- `hover_card` も 2 つを受け取り、1 つ目にマウスを置いている間だけ 2 つ目を表示します。

コンテキストメニューとホバーカードはキーボードでは開けないので、同じ内容をほかの場所でも見られるようにしてください。

## コンポーネント一覧

| 用途 | コンポーネント |
|---|---|
| ボタン | `button`, `button_group`, `toggle`, `toggle_group` |
| フォーム | `field`, `input`, `input_group`, `addon`, `checkbox`, `toggle_switch`, `radio_group`, `select`, `combobox`, `number_input`, `input_otp`, `calendar`, `date_picker` |
| ページ | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details`, `navigation_menu`, `carousel`, `resizable`, `header`, `footer` |
| コンテンツ | `card`, `item`, `table`, `data_table`, `badge`, `avatar`, `avatar_group`, `chart`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `separator`, `kbd`, `code`, `a`, `i` |
| ウィンドウの手前 | `dialog`, `alert_dialog`, `drawer`, `menu`, `menubar`, `context_menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` は記号を表示します。`command` は、操作の一覧が付いた検索欄です。

## 見た目を変える

コンポーネントは、あなたが使うのと同じ要素でできていて、見た目は Oxy 自身のスタイルファイルにあるルールで決まります。あなたのルールのほうが優先されるので、すべて変えられます。

1 か所だけ変えるには、props を使うか、同じ名前を後ろにつなげます。メニューとポップオーバーでは、開いたパネルに効きます。

[code]

アプリ全体を変えるには、`.style` ファイルにルールを書きます。どのコンポーネントにも `oxy-` で始まるクラスがあり、その中の部品にもあります。`variant` と `size` には好きな名前を付けられます。

[code]

| 部品 | 場所 |
|---|---|
| `.oxy-lines`, `.oxy-title` | `item`、`alert`、`toast`、説明付きの選択肢にある 2 行と、その 1 行目 |
| `.oxy-choice` | `checkbox`、`toggle_switch`、`radio` のラベル。`:checked` も使えます |
| `.oxy-menu`, `.oxy-popover` | メニューや select のパネルと、ポップオーバーのパネル |
| `.oxy-addon`, `.oxy-error` | `input_group` の端の部分と、`field` のエラー |
| `.oxy-handle`, `.oxy-dot`, `.oxy-slide` | `resizable` の線と、`carousel` の点と表示中の子要素 |
| `.oxy-sort` | `data_table` の、並べ替えに使う見出し |
| `.oxy-navigation-panel` | `navigation_item` の下に開く部分 |
| `.oxy-series-1` から `.oxy-series-8` | `chart` の各系列の `color`。系列の順に使われます |

すべてのルールは [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) にあります。参考にしたり、コピーしたりできます。

## 記号

`o.i("star")` は記号を表示します。`.child(o.i("star"))` と書くとボタンの中に入ります。使える名前は次のとおりです。

[code]

Linux では、Blood が普通の文字で記号を描くので、見た目が簡素なものもあります。たとえば `magnifyingglass` は `?` になります。

`chevron.forward` と `chevron.backward` は Oxy が用意した名前です。文字が進む向きと、その反対の向きを指します。[右から左へ](style.md)並ぶウィンドウでも正しい向きになります。

## 自分で作る

コンポーネントは、要素を返す関数です。

[code]

`blood map --sig 'oxy.native.*'` で、すべてのコンポーネントと引数を一覧できます。それぞれの実例は [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) にあります。

複数行のテキスト入力欄は、まだありません。先に Blood が対応する必要があります ([blood#2249](https://github.com/anomalyco/blood/issues/2249))。
