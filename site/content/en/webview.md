# Show a web page

A webview app shows your page in the webview that the system already has, so the app stays small. The page talks to Blood through one object, `oxy`.

## Show the state

`oxy.onState` runs your function now and after every change:

```js
oxy.onState((state) => {
  document.querySelector("output").textContent = state.count;
});
```

It returns a function that stops it. Put text from the state in the page with `textContent`, never with `innerHTML`, because a person could type HTML.

## Send a message

```js
oxy.send("Add");                 // Add
oxy.send({ Rename: "Ann" });     // Rename(str)
await oxy.send("Save");          // waits until the new state is there
```

The page can send only the messages in your enum. Anything else is refused.

## Call functions instead

Some pages keep their own state and only need answers. Use `oxy.webview.serve` instead of `run`. The names in the `match` are the only functions that the page can reach:

```blood
@derive(std.Json) struct Person { name: str }

fn greet(p: Person) -> str { "Hello, ${p.name}!" }

fn answer(call: oxy.webview.Call) -> oxy.webview.Answer {
    match call.name {
        "greet" => call.handle(greet)
        _ => call.not_allowed()
    }
}

pub fn main() fails { oxy.Error } {
    provide { oxy.webview.Host } { oxy.webview.serve(WINDOW, PAGE, answer)? }
}
```

```js
const text = await oxy.call("greet", { name: "Ann" });
```

For a function that can fail, use `attempt` instead of `handle`. The promise in the page then fails with its reason.

## Another website beside your page

Many websites refuse to be in an `iframe`. `oxy.webview.View` shows one in a part of the window, in front of the page. Only the [websites](safety.md#websites) that you list can be in it, also when somebody clicks a link there. The website cannot reach your page or your functions:

```blood
const SIDE: oxy.webview.View = oxy.webview.View { name: "side" }

@derive(std.Json) struct Shown { address: str, at: oxy.webview.Place }

fn open(s: Shown) -> bool needs { oxy.webview.WebviewSys } fails { oxy.Error } {
    SIDE.open(s.address, s.at)?
    true
}
fn place(at: oxy.webview.Place) -> bool needs { oxy.webview.WebviewSys } {
    SIDE.place(at)
    true
}
```

In the `match`, a function that can fail stands in a closure with `try`. The function around the `match` also says `needs { oxy.webview.WebviewSys }`:

```blood
"open" => call.attempt { s: Shown => try open(s) }
"place" => call.handle(place)
```

The view does not move with the page. So keep an empty element where it belongs, and tell Blood when that element moves:

```js
const side = document.querySelector("#side");
const place = () => oxy.call("place", side.getBoundingClientRect());
await oxy.call("open", { address: "https://en.wikipedia.org", at: side.getBoundingClientRect() });
new ResizeObserver(place).observe(side);   // another size
addEventListener("resize", place);         // another place in the window
```

When the page can scroll, or moves the element in another way, call `place` then too.

With `run`, the page sends a message in place of the call, such as `Website(oxy.webview.Place)`, and `update` opens the view. It needs `oxy.webview.WebviewSys` for that. The state stays when the page loads again and the view does not, so let the page send this message at each start.

`navigate` goes to another address and `scroll` to a place in it. A menu of your page that has to be in front needs `hide`, and `show` afterwards. `close` ends the view, and so does a page that loads again. A link that asks for a window of its own, such as one with `target="_blank"`, does nothing, in the view and in your page. For the person's browser, there is `oxy.desktop.open_link`.

## Light and dark

The page gets the system's setting as `prefers-color-scheme`, like any website, and the title bar follows it too. `light-dark()` in CSS has a color for each:

```css
:root { color-scheme: light dark }
body { background: light-dark(#F6F7F9, #0F1114); color: light-dark(#16191E, #E6E8EC) }
```

When your page is only dark, set `color_scheme: .Dark` in `oxy.Window`, so that the title bar is dark as well. `oxy.set_color_scheme` in `update` changes both while the app runs.

## What works

The webview is WebView2 on Windows and WebKitGTK on Linux, so new web features can differ a little. What the page saves in `localStorage` is there at the next start. F12 opens the developer tools while you make the app, and never in the app that `oxy build` made.
