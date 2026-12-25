# Item

列表里的一项，或一个设置项：两行文字，末尾放它的附属内容。

![两个设置项，末尾分别是标签和按钮](pictures/item.png)

[code]

## 组成列表

![两个人，末尾是他们的首字母](pictures/item-list.png)

[code]

列表会变化时，和 React 一样给每一项一个 `key`，窗口才能分清谁是谁。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `title` | 第一行 |
| `text` | 第二行，或 `""` |
| `children` | 末尾的内容 |
| `onClick` | 让整项成为可以用鼠标点击的按钮 |

## 外观

| 部分 | 说明 |
|---|---|
| `.oxy-item` | 外框 |
| `.oxy-item > .oxy-lines` | 两行文字 |
| `.oxy-title` | 其中的第一行 |
