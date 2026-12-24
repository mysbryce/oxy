# Updates and links

## Let the app update itself

An installed app can load its next version, check that it came from you, and replace itself. The files can be on any web server, or in your GitHub releases.

1. Run `oxy key` once. It makes the key that signs your versions, and shows two lines for `oxy.json`: the address of your files and the public half of the key.
2. Add a `Dep` on `oxy.update` in `package.blood`, written like the one on `oxy.desktop`.
3. Give the updates a place in the state and in the messages:

```blood
@derive(std.Json) pub struct State { updates: oxy.update.State = oxy.update.State {} }
@derive(std.Json) pub enum Msg { Update(oxy.update.Msg) }

fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys, oxy.update.UpdateSys } {
    match msg {
        .Update(m) => oxy.update.update(mut s.updates, move m, UPDATES, Msg.Update)
    }
}
```

`oxy build` writes `UPDATES`, and `main` provides `oxy.update.UpdateSys`.

> [!WARNING]
> Keep a copy of the key. Without it, the apps that people have cannot update.

| Message | What it does |
|---|---|
| `.Update(.Check)` | looks for a new version |
| `.Update(.Install)` | installs it, and opens the app again |

`s.updates.step` says what to show: `Checking`, `Newest`, `Ready`, `Loading` or `Failed`. To look at every start, call `oxy.send(Msg.Update(.Check))` in `main`, before `run`.

For each version, raise `version` in `package.blood`, run `oxy build` on each system, and put the installers and the `update-*.json` files at the address. On Linux, the app must come from the `.deb`, and the system asks for a password.

## Open the app from a link

With `"links": "my-app"` in `oxy.json`, the installed app opens links such as `my-app://open?id=5`. Call this in `main`, before `run`, and `update` gets each link as a message:

```blood
oxy.on_link("my-app", Msg.Link)    // for Link(str) in Msg
```

When the app is open already, it gets the link too, and no second one starts. Any website can make such a link, so check what is in it before you use it.
