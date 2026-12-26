# コンポーネント

ネイティブアプリには、ボタンからグラフまで 50 種類以上のコンポーネントがあります。キーボードとスクリーンリーダーに対応していて、スタイルを書かなくても見た目が整います。

コンポーネントごとに、画像、例、指定できるものを載せたページがあります。コンポーネントは `o` の関数で、要素を置ける場所ならどこにでも置けます。

[code]

`onChange` を付けた要素には、その中でクリックされたものの `value` が届きます。そのため、リスト、ラジオボタンのグループ、タブ、メニューは、メッセージ 1 つで足ります。

## ボタン

- [Button](components/button.md)
- [Button group](components/button-group.md)
- [Toggle](components/toggle.md)
- [Toggle group](components/toggle-group.md)

## フォーム

- [Form](components/form.md)
- [Field](components/field.md)
- [Input](components/input.md)
- [Input group](components/input-group.md)
- [Number input](components/number-input.md)
- [Input OTP](components/input-otp.md)
- [Checkbox](components/checkbox.md)
- [Switch](components/switch.md)
- [Radio group](components/radio-group.md)
- [Select](components/select.md)
- [Combobox](components/combobox.md)
- [Slider](components/slider.md)
- [Calendar](components/calendar.md)
- [Date picker](components/date-picker.md)

複数行の入力欄はまだありません。先に Blood の対応が必要です ([blood#2249](https://github.com/anomalyco/blood/issues/2249))。

## ページ

- [Tabs](components/tabs.md)
- [Sidebar](components/sidebar.md)
- [Breadcrumb](components/breadcrumb.md)
- [Pagination](components/pagination.md)
- [Navigation menu](components/navigation-menu.md)
- [Accordion](components/accordion.md)
- [Carousel](components/carousel.md)
- [Resizable](components/resizable.md)

## コンテンツ

- [Card](components/card.md)
- [Item](components/item.md)
- [Log](components/log.md)
- [Table](components/table.md)
- [Data table](components/data-table.md)
- [Badge](components/badge.md)
- [Avatar](components/avatar.md)
- [Chart](components/chart.md)
- [Image](components/image.md)
- [Alert](components/alert.md)
- [Empty](components/empty.md)
- [Progress](components/progress.md)
- [Spinner](components/spinner.md)
- [Skeleton](components/skeleton.md)
- [Separator](components/separator.md)
- [Kbd](components/kbd.md)
- [Link](components/link.md)
- [Symbol](components/symbol.md)

## ウィンドウの手前に出るもの

- [Dialog](components/dialog.md)
- [Alert dialog](components/alert-dialog.md)
- [Drawer](components/drawer.md)
- [Menu](components/menu.md)
- [Context menu](components/context-menu.md)
- [Menubar](components/menubar.md)
- [Popover](components/popover.md)
- [Hover card](components/hover-card.md)
- [Tooltip](components/tooltip.md)
- [Toast](components/toast.md)
- [Command](components/command.md)

## 見た目を変える

コンポーネントは自分で使うのと同じ要素でできていて、見た目は Oxy 独自のスタイルファイルにあるルールの一覧です。自分のルールのほうが強いので、すべて変えられます。

特定の場所だけ変えるには、props に書くか、同じ名前のメソッドを後ろに付けます。メニューやポップオーバーでは、開くパネルに効きます。

[code]

アプリ全体を変えるには、`.style` ファイルにルールを書きます。各コンポーネントには `oxy-` で始まるクラスがあり、どのクラスかは各ページに書いてあります。`variant` や `size` にはどんな名前でも付けられます。

[code]

ルールに書けることはすべて[スタイル](style.md)にあります。Oxy のルールはすべて [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) にあるので、読んだりコピーしたりできます。

## 自分で作る

コンポーネントは、要素を返す関数です。

[code]

`blood map --sig 'oxy.native.*'` は、Oxy のすべてのコンポーネントと、それぞれが受け取るものを一覧にします。[examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) では、1 つずつ確認できます。
