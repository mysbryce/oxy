# Say what a page may do

A page can do nothing that your Blood code does not list. The lists are part of the program, so nothing in the page can change them.

## Functions and messages

With `run`, the page can send only the messages in your enum. With `serve`, it reaches only the names in your `match`. Only the app's own page can do this. Frames from other websites get no `oxy` object, and their messages are refused.

## Websites

The page loads from, sends to and goes to the listed websites and its own files. Without a list, it reaches no other computer:

```blood
const WINDOW: oxy.Window = oxy.Window { id: "my-app", title: "My app", websites: ["https://api.example.com"] }
```

A WebSocket needs a line of its own, such as `wss://live.example.com`. WebRTC is always off.

> [!WARNING]
> When you list a website, two small gaps stay open on Windows, because Chromium has no rule for them. A script in the page can load an address on any website ahead of time, and a worker made from the app's own files has no limits. Do not put code in the page that you do not trust.

## Only your own scripts

`own_scripts_only: true` in `oxy.Window` lets the page run only the scripts that are files of the app. A script inside the HTML, an `onclick` in a tag and `eval` then do nothing. So when somebody gets HTML of theirs into the page, no script in it runs. WebAssembly still works. Move such code of your own to a file first, also the script in the page of a new app without a web tool.

It is for frames in the page too, and also a listed website cannot add a script. While a web tool serves the page during `oxy dev`, the usual rules hold, because its reload needs a script of its own. So try the app that `oxy build` made before you release it.

## Files

When a page sends the name of a file, ask `oxy.files` for its path. The name can never lead out of the folder, not with `..`, a full path, a link or a special name of Windows. It needs a `Dep` on `oxy.files` with `caps: [.Fs]` in `package.blood`:

```blood
let notes = oxy.files.folder("notes")?
let path = notes.file(name)?   // fails with Refused.BadName
```

## Secrets

The page gets the whole state. Never put a password or a token in it. Keep it with `oxy.desktop.save_secret`, and load it in `update` where the app uses it.

## Tell us about a problem

Please report a security problem in private, as [SECURITY.md](https://github.com/mysbryce/oxy/blob/main/SECURITY.md) says.
