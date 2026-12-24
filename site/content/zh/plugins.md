# 插件

插件是给应用增加函数的 Blood 包。它不需要了解 Oxy，所以任何 Blood 包都可以当插件。

## 添加插件

写出它需要的权限，例如读取环境变量要用 `Env`。如果插件需要的权限超出了你允许的范围，Blood 会拒绝它：

[code]

webview 应用要在 `src-oxy/` 里运行这条命令。

## 使用插件

可以在 `update` 里调用。如果网页使用 `serve`，就逐个写出允许调用的函数，其他函数网页都调用不到：

[code]

外层函数要写明插件需要什么，这里是 `needs { std.sys.Env }`，再由 `main` 用 `std.sys.SystemEnv` 提供。完整的应用见 [examples/plugin](https://github.com/mysbryce/oxy/tree/main/examples/plugin)。

## 信任插件之前

- `websites` 只限制网页，不限制插件。有 `Net` 权限的插件可以访问任何网站。
- 需要 `--allow-ffi` 的插件含有 C 代码，任何权限都限制不了它。只有信任作者时才添加。
- 像上面那样指定准确的 commit，这样以后就没有人能替换掉这个插件。

## 自己写插件

复制 [oxy-plugin-example](https://github.com/mysbryce/oxy-plugin-example)，再改写里面的函数。
