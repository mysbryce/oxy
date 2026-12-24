# 制作安装程序

`oxy build` 会生成应用的正式版并打包，不需要其他工具。

| | Windows | Linux |
|---|---|---|
| 带窗口的安装程序 | `my-app-1.0.0-setup.exe` | |
| 安装包 | `my-app-1.0.0.msi` | `my-app_1.0.0_amd64.deb` |
| 便携版，解压后直接运行 | `my-app-1.0.0-portable.zip` | `my-app-1.0.0-amd64.tar.gz` |
| 只有应用的文件夹 | `my-app/` | `my-app/` |

这些文件在 `release` 文件夹里。webview 应用的这个文件夹在 `src-oxy/` 中。如果只要一种，就写上它的名字：`oxy build setup`、`msi`、`deb` 或 `portable`。每个系统只能生成自己的文件，所以要在 Windows 和 Linux 上各运行一次。

## 用户会看到什么

| 位置 | 内容 |
|---|---|
| `oxy.json` 里的 `title`、`publisher` 和 `description` | 名称和说明文字 |
| `icon.png`，256 x 256 像素 | 窗口、托盘和应用列表里的图标 |
| `package.blood` 里的 `version` | 版本号。新的安装程序会替换旧的应用，旧的安装程序则会拒绝安装 |

## 该分发哪个文件

在 Windows 上，把 `setup.exe` 放到你的网站上。它会显示一个窗口，只为当前用户安装应用并打开它，所以不需要管理员权限。`.msi` 里是同一个应用，适合要在很多电脑上安装的公司。

> [!NOTE]
> Oxy 还不会给文件签名，所以 Windows 在启动不认识的应用之前会发出警告。

## 设计安装程序的窗口

[code]

这条命令会生成 `installer/` 文件夹，里面是一个小的 Oxy 应用，使用和你的应用相同的前端。进入这个文件夹，用 `oxy dev` 启动，然后随意修改。里面还没有打包应用时，它只是演示，不会安装任何东西。下一次 `oxy build` 就会使用它。
