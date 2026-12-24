# Make installers

`oxy build` makes the release version of your app and packs it. It needs no other tools.

| | Windows | Linux |
|---|---|---|
| Installer with a window | `my-app-1.0.0-setup.exe` | |
| Installer | `my-app-1.0.0.msi` | `my-app_1.0.0_amd64.deb` |
| Portable: unpack it and start the app | `my-app-1.0.0-portable.zip` | `my-app-1.0.0-amd64.tar.gz` |
| Only the app, in a folder | `my-app/` | `my-app/` |

They are in the folder `release`, which is in `src-oxy/` for a webview app. To make only one kind, name it: `oxy build setup`, `msi`, `deb` or `portable`. Each system makes its own files, so run it once on Windows and once on Linux.

## What people see

| Where | What |
|---|---|
| `title`, `publisher` and `description` in `oxy.json` | the name and the texts |
| `icon.png`, 256 x 256 pixels | the picture on the window, in the tray and in the list of apps |
| `version` in `package.blood` | the version. A newer installer replaces an older app, and an older one refuses |

## Which file to give away

On Windows, put `setup.exe` on your website. It shows a window, installs the app for that one person and opens it, so nobody has to be an administrator. The `.msi` has the same app inside, for companies that install it on many computers.

> [!NOTE]
> Oxy does not sign the files yet, so Windows warns people before it starts an app that it does not know.

## Design the installer's window

```sh
oxy installer
```

This makes the folder `installer/`, a small Oxy app with the same front end as yours. Go there, start it with `oxy dev`, and change what you like. Without a packed app it only acts, so nothing is installed. The next `oxy build` uses it.
