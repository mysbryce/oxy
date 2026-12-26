# 参考

## oxy 命令

| 命令 | 作用 |
|---|---|
| `oxy create` | 先问要做什么，再创建新应用。`oxy new` 是同一个命令 |
| `oxy create NAME --native` | 不提问，在 `NAME` 文件夹里创建原生应用 |
| `oxy create NAME --webview` | 创建显示网页的应用 |
| `oxy create NAME --vite TEMPLATE` | 用 Vite 创建网页，例如 `react-ts` |
| `oxy init` | 把 Oxy 加到这个文件夹里的[网页项目](web-tools.md#add-oxy-to-a-page-that-you-have) |
| `oxy dev` | 运行应用，直到窗口关闭，并显示文件的每次改动 |
| `oxy test` | 运行测试，`oxy test -k NAME` 只运行其中一部分 |
| `oxy build` | 生成正式版和安装程序 |
| `oxy build KIND` | 只生成一种：`setup`、`msi`、`deb`、`portable` 或 `folder` |
| `oxy installer` | 把安装程序的窗口放进应用里，方便修改 |
| `oxy key` | 生成给新版本签名的密钥 |
| `oxy doctor` | 检查电脑上有没有 Oxy 需要的所有东西，并说明缺少的怎么安装 |
| `oxy --version` | 显示版本号，并说明有没有更新的版本。`oxy create` 也会提示 |

## oxy.json

路径从这个文件所在的文件夹算起。

| 名称 | 含义 |
|---|---|
| `title` | 用户看到的名称 |
| `publisher` | 开发者 |
| `description` | 用一行说明应用的用途 |
| `links` | 打开应用的链接的开头部分，例如 `my-app` |
| `files` | 用应用打开的文件的扩展名，例如 `["note"]` |
| `updates` | 新版本的地址，由 `oxy key` 给出 |
| `key` | 公钥，由 `oxy key` 给出 |
| `page` | 存放最终网页的文件夹 |
| `dev` | 启动 Web 工具服务器的命令 |
| `devUrl` | 该服务器的地址 |
| `build` | 生成最终网页的命令 |
| `types` | 存放 TypeScript 类型的文件，以 `.d.ts` 结尾 |

最后五项只用于 webview 应用。

## oxy.Window

| 字段 | 默认值 | 含义 |
|---|---|---|
| `id` | 必填 | 应用数据文件夹的名称，要和 `package.blood` 里的名称一致 |
| `title` | 必填 | 标题栏上的文字 |
| `width`, `height` | 800, 600 | 第一次启动时的大小，单位是点 |
| `min_width`, `min_height` | 0, 0 | 窗口能缩到的最小尺寸 |
| `resizable` | `true` | 设为 `false` 时，窗口保持 `width` 和 `height` 的大小。Linux 上的原生应用暂时会忽略它 |
| `always_on_top` | `false` | 设为 `true` 时，窗口始终在最前面，仅限 Windows |
| `title_bar` | `true` | 设为 `false` 会隐藏系统的标题栏 |
| `transparent` | `false` | 露出窗口后面的内容 |
| `color_scheme` | `.System` | 窗口不跟随[系统](style.md#light-and-dark)时，设为 `.Light` 或 `.Dark` |
| `one_window` | `true` | 设为 `false` 时，再次启动应用会打开另一个窗口 |
| `close_to_tray` | `false` | 设为 `true` 时，关闭窗口后应用会[留在托盘里](desktop.md#stay-in-the-tray) |
| `websites` | 无 | 网页可以访问的网站 |
| `own_scripts_only` | `false` | 设为 `true` 时，网页只能运行[属于应用文件的脚本](safety.md#only-your-own-scripts) |
| `zoom` | 1 | [窗口中所有内容](windows.md#make-everything-larger)的大小 |

## 升级 Oxy

应用会一直使用原来的 Oxy 版本，直到你自己修改。先按[安装 Oxy](install.md) 下载新的 `oxy` 命令，再把 `package.blood` 里 Oxy 的每个 `tag` 都改成这个版本，例如 `tag: "v0.7.14"`。然后在该文件所在的文件夹运行：

[code]

有哪些新内容、应用里需要改什么，请看 [changelog](https://github.com/mysbryce/oxy/blob/main/CHANGELOG.md)（英文）。

## 查找更多信息

Blood 知道应用所用版本的每一个函数：

[code]

整个网站合成一个文件，供 AI 智能体阅读（英文）：[llms-full.txt](../llms-full.txt)。
