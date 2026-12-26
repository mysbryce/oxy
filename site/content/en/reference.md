# Reference

## The oxy command

| Command | What it does |
|---|---|
| `oxy create` | asks what to make, and makes a new app. `oxy new` is the same command |
| `oxy create NAME --native` | makes a native app in the folder `NAME`, without questions |
| `oxy create NAME --webview` | makes an app that shows a web page |
| `oxy create NAME --vite TEMPLATE` | makes a web page with Vite, such as `react-ts` |
| `oxy init` | puts Oxy into the [web project](web-tools.md#add-oxy-to-a-page-that-you-have) in this folder |
| `oxy dev` | runs the app until its window closes, and shows each change in its files |
| `oxy test` | runs the tests, and `oxy test -k NAME` only some of them |
| `oxy build` | makes the release version and its installers |
| `oxy build KIND` | makes only one: `setup`, `msi`, `deb`, `portable` or `folder` |
| `oxy installer` | puts the window of the installer into the app, to change it |
| `oxy key` | makes the key that signs new versions |
| `oxy doctor` | looks for everything that Oxy needs on this computer, and says how to get the rest |
| `oxy --version` | says which version this is, and whether there is a newer one. `oxy create` says it too |

## oxy.json

Paths start at the folder of this file.

| Name | What it is |
|---|---|
| `title` | the name that people see |
| `publisher` | who made it |
| `description` | what it does, in one line |
| `links` | the start of links that open the app, such as `my-app` |
| `files` | the extensions of the files that open with the app, such as `["note"]` |
| `updates` | the address of new versions, from `oxy key` |
| `key` | the public half of your key, from `oxy key` |
| `page` | the folder with the finished page |
| `dev` | the command that starts the web tool's server |
| `devUrl` | the address of that server |
| `build` | the command that makes the finished page |
| `types` | the file for the TypeScript types, which ends in `.d.ts` |

The last five are only for webview apps.

## oxy.Window

| Field | Without it | What it is |
|---|---|---|
| `id` | needed | names the app's data folder. Keep it equal to the name in `package.blood` |
| `title` | needed | the text in the title bar |
| `width`, `height` | 800, 600 | the size at the first start, in points |
| `min_width`, `min_height` | 0, 0 | the smallest size that a person can give the window |
| `resizable` | `true` | `false` keeps the window at `width` and `height`. A native app on Linux ignores it for now |
| `always_on_top` | `false` | `true` keeps the window in front of all others, only on Windows |
| `title_bar` | `true` | `false` hides the system's title bar |
| `transparent` | `false` | shows what is behind the window |
| `color_scheme` | `.System` | `.Light` or `.Dark` when the window should not follow [the system](style.md#light-and-dark) |
| `one_window` | `true` | `false` opens another window when the app starts again |
| `close_to_tray` | `false` | `true` keeps the app [in the tray](desktop.md#stay-in-the-tray) when its window closes |
| `websites` | none | the websites that a page may reach |
| `own_scripts_only` | `false` | `true` lets a page run only the [scripts that are files of the app](safety.md#only-your-own-scripts) |
| `zoom` | 1 | how large [everything in the window](windows.md#make-everything-larger) is |

## Get a newer Oxy

An app keeps its version of Oxy until you change it. Download the new `oxy` command as on [Install Oxy](install.md), and write its version in every `tag` of Oxy in `package.blood`, such as `tag: "v0.7.15"`. Then run this in the folder of that file:

```sh
blood pkg update
```

The [changelog](https://github.com/mysbryce/oxy/blob/main/CHANGELOG.md) says what is new, and what you have to change in your app.

## Look something up

Blood knows every function of the version that your app uses:

```sh
blood map --sig 'oxy.*'
blood show oxy.desktop.open_file
```

All of this website in one file, for an AI agent: [llms-full.txt](llms-full.txt).
