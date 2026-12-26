# 使用 Vite、React 和 TypeScript

Oxy 只加载最终结果，所以能配合任何 Web 工具。这个工具有自己的文件夹，命令、编辑器设置和软件包都和平时一样使用。

[code]

## 设置

你需要先安装 [Node.js](https://nodejs.org)。运行 `oxy create`，选择 Webview，再选一个框架。Oxy 会从 [Vite](https://vite.dev/) 取得这个模板，放进一个使用状态和消息的小应用，并安装软件包。`oxy create my-app --vite react-ts` 做同样的事，但不提问。模板的名字如下：

| 框架 | TypeScript | JavaScript |
|---|---|---|
| React | `react-ts` | `react` |
| React + React Compiler | `react-compiler-ts` | `react-compiler` |
| Vue | `vue-ts` | `vue` |
| Svelte | `svelte-ts` | `svelte` |
| Solid | `solid-ts` | `solid` |
| Preact | `preact-ts` | `preact` |
| Lit | `lit-ts` | `lit` |
| Qwik | `qwik-ts` | `qwik` |
| 不用框架 | `vanilla-ts` | `vanilla` |

工具的命令写在 `src-oxy/oxy.json` 里：

[code]

路径从 `src-oxy/` 算起，命令在 `src-webview/` 里运行。现在 `oxy dev` 会启动 Vite 并显示网页，保存文件后网页随之更新。`oxy build` 会运行 `build` 里的命令，再把 `page` 指定的文件夹打包。

如果用别的工具，把它的文件放进 `src-webview/`，再修改这些命令。

## 把 Oxy 加到现有的页面

在 Web 项目的文件夹里运行 `oxy init`，它只会添加一个文件夹 `src-oxy/`，不改动其他文件：

[code]

它读取 `package.json`，找出 Web 工具、相关命令和包管理器，并写入 `src-oxy/oxy.json`。它认识 Vite、SvelteKit、Next.js、Nuxt、Astro、Angular、Create React App 和 Vue CLI。你的项目可能使用别的端口或文件夹，所以请核对它显示的内容。

之后页面里就有 `oxy` 对象，用法见[显示网页](webview.md)。普通浏览器里没有它，如果页面也要在浏览器里运行，先用 `if (window.oxy)` 判断。

应用里没有 Web 服务器。Next.js 或 SvelteKit 这类还会生成服务器的工具，必须设置为把页面输出为文件。

## 从 Blood 得到类型

在 `types` 里写一个文件名，`oxy` 就会把状态和消息的 TypeScript 类型写进去。这段 Blood 代码

[code]

会变成下面的类型：

[code]

这样编辑器就认识每个字段和每条消息。如果 `build` 先运行 `tsc`，写错的消息会让构建停下：

[code]

## 在 React 里使用状态

[code]

新应用的 `src/App.tsx` 里已经有这段代码，其他框架也有各自的写法。在组件里调用 `useOxyState()`，用 `oxy.send({ Toggle: task.id })` 发送消息。完整的应用和测试在 [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react)。
