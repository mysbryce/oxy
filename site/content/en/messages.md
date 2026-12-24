# State and messages

An Oxy app is three things, whichever front end it uses. The **state** is a struct with everything the app knows. A **message** says what happened. `update` gets the state and one message, and changes the state.

```blood
@derive(std.Json) pub struct State { tasks: Vec<str> = [], text: str = "" }
@derive(std.Json) pub enum Msg { Type(str), Add, Clear }

fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys } {
    match move msg {
        Msg.Type(text) => s.text = move text
        Msg.Add => { s.tasks.push(s.text.clone()); s.text = "" }
        Msg.Clear => s.tasks.clear()
    }
}
```

After each message, the window shows the new state. You never change the window yourself.

## Start with a state

`run` takes the first state. To keep something until the next start, save it in `update` and load it in `main`:

```blood
let first = oxy.desktop.load_settings(WINDOW, State {})
oxy.webview.run(WINDOW, first, update, PAGE)?
```

## Send a message from your own code

| Call | What it does |
|---|---|
| `oxy.send(Msg.Start)` | sends the message after the current one |
| `oxy.send_after(1000, Msg.Tick)` | sends it a second later |

Call `oxy.send` in `main`, before `run`, for what the app does when it starts. A clock sends itself the next `Tick` each time it gets one.

## One app, both front ends

`oxy.native.run` and `oxy.webview.run` take the same window, state and `update`. Only the last part differs: a `view` and a style, or a page. So the same app can have both, as in [examples/counter](https://github.com/mysbryce/oxy/tree/main/examples/counter).

While `update` runs, the window cannot react. Keep it short.
