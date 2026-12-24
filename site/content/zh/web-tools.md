# 使用 Vite、React 和 TypeScript

Oxy 只加载最终结果，所以能配合任何 Web 工具。这个工具有自己的文件夹，命令、编辑器设置和软件包都和平时一样使用。

[code]

## 设置

1. 创建应用：`oxy new my-app --webview`。
2. 删除 `src-webview/`，用 `npm create vite@latest src-webview` 创建同名的 Vite 项目，然后在里面运行 `npm install`。
3. 在 `src-oxy/oxy.json` 里写上工具的命令：

[code]

路径从 `src-oxy/` 算起，命令在 `src-webview/` 里运行。现在 `oxy dev` 会启动 Vite 并显示网页，保存文件后网页随之更新。`oxy build` 会运行 `build` 里的命令，再把 `page` 指定的文件夹打包。

## 从 Blood 得到类型

在 `types` 里写一个文件名，`oxy` 就会把状态和消息的 TypeScript 类型写进去。这段 Blood 代码

[code]

会变成下面的类型：

[code]

这样编辑器就认识每个字段和每条消息。如果 `build` 先运行 `tsc`，写错的消息会让构建停下：

[code]

## 在 React 里使用状态

[code]

在组件里调用 `useOxyState()`，用 `oxy.send({ Toggle: task.id })` 发送消息。完整的应用和测试在 [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react)。
