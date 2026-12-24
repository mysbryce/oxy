# Plugins

A plugin is a Blood package that adds functions to your app. It does not need to know Oxy, so any Blood package can be one.

## Add one

Name the permissions that it needs, such as `Env` for environment variables. Blood refuses a plugin that needs more than you allow:

```sh
blood pkg add github:mysbryce/oxy-plugin-example@cd829e26b3feb6f16f1e4777cda3219c14ecae9a --name computer --caps Env
```

In a webview app, run this in `src-oxy/`.

## Use it

Call it from `update`, or name each function that a page with `serve` may call. The page cannot reach the others:

```blood
match call.name {
    "computer.name" => call.attempt { _: std.json.Value => try computer.name() }
    _ => call.not_allowed()
}
```

The function around this says what the plugin needs, here `needs { std.sys.Env }`, and `main` provides it with `std.sys.SystemEnv`. [examples/plugin](https://github.com/mysbryce/oxy/tree/main/examples/plugin) is a complete app.

## Before you trust one

- `websites` limits the page, not the plugin. A plugin with the permission `Net` can reach any website.
- A plugin that needs `--allow-ffi` contains C code, which no permission limits. Add it only when you trust its author.
- Name an exact commit, as above, so that nobody can change the plugin later.

## Make one

Copy [oxy-plugin-example](https://github.com/mysbryce/oxy-plugin-example), and change its functions.
