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

## Work that takes long

While `update` runs, the window cannot react. So a download, a connection or a long calculation needs a thread of its own. `fork` starts one, and `oxy.send` brings the results back, because any thread can call it:

```blood main.blood
pub fn main() fails { oxy.Error } {
    provide { oxy.native.Host, oxy.desktop.DesktopSys, std.tasks.Tasks = std.tasks.PoolTasks } {
        let orders = std.sync.Channel.unbounded<Order>()
        let end = scope {
            let work = fork { do_orders(orders) }
            let end = try oxy.native.run(WINDOW, State {}, { mut s, move msg => update(mut s, move msg, orders) }, view, STYLE)
            std.sync.Channel.close(orders)
            std.tasks.Task.join_ok(move work)
            end
        }
        std.sync.Channel.release(move orders)
        end?
    }
}
```

`orders` is the way to the other thread, and `Order` is an enum of your own. `update` puts something into it with `orders.try_send(.Load("notes.txt"))`, and returns at once. The thread takes one after the other, and says what came out:

```blood services/orders.blood
fn do_orders(orders: std.sync.Channel<Order>) needs { oxy.WindowSys } {
    loop {
        let order = orders.recv() catch { _ => return }
        oxy.send(Msg.Loaded(result_of(order)))
    }
}
```

`recv` waits for the next order. After the window has closed, `main` closes the channel. Then `recv` fails, and the thread ends.

The [chat in the showcase](showcase.md) keeps its connection in this way. Before 0.7.14, only code on the window's own thread could call `oxy.send`.

## One app, both front ends

`oxy.native.run` and `oxy.webview.run` take the same window, state and `update`. Only the last part differs: a `view` and a style, or a page. So the same app can have both, as in [examples/counter](https://github.com/mysbryce/oxy/tree/main/examples/counter).
