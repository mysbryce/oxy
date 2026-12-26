# Progress

显示某件事进行到了哪里。不知道要花多长时间时，用[加载圈](spinner.md)。

![填充到百分之六十的进度条](pictures/progress.png)

[code]

`value` 是字符串形式的数字。不用 `min` 和 `max` 另外指定时，范围是 0 到 100。

## 带文字

![一个文件和它的大小，下面是进度条](pictures/progress-words.png)

[code]

另一个线程里的任务用 `oxy.send` 报告进度，见[状态和消息](../messages.md)。

## 接收的内容

| 名称 | 作用 |
|---|---|
| `value` | 字符串形式的当前进度 |
| `min`, `max` | 两端的值：不写时是 0 和 100 |
| `ariaLabel` | 它表示什么，给屏幕阅读器用 |

## 外观

已完成的部分使用文字颜色：

[code]
