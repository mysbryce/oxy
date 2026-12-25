# Symbol

按名称使用的小图标，和周围的文字一样大。

![文件夹、星星和铃铛](pictures/symbol.png)

[code]

屏幕阅读器会跳过符号，所以只有符号的按钮需要 `ariaLabel`。

## 全部符号

![所有符号和它们的名称](pictures/symbol-all.png)

[code]

这是它们在 Windows 上的样子。在 Linux 上，Blood 用普通字符绘制符号，所以有些会比较简单：`magnifyingglass` 在那里显示为 `?`。

`chevron.forward` 和 `chevron.backward` 是 Oxy 自己的名字，分别指向文字前进的方向和文字开始的方向，在[从右到左](../style.md)的窗口里也是对的。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `name` | 上面的某个名称，也是第一个参数 |
| `fontSize` | 大小 |
| `color` | 颜色 |
