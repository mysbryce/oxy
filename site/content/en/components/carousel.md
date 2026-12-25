# Carousel

Shows one of its children at a time, with arrows and a dot for each.

![The first of three cards, with dots below it](pictures/carousel.png)

```blood
o.carousel(s.slide, [
    o.card(.{}, [o.h3("Write"), o.p("Notes in plain text.")]),
    o.card(.{}, [o.h3("Find"), o.p("Every word in every note.")]),
    o.card(.{}, [o.h3("Share"), o.p("One file, by mail or by link.")]),
]).onChange(Msg.Slide)
```

The first argument is the number of the child that shows, which starts at 1. `onChange` gets the next one as text, as in a [pagination](pagination.md).

## By itself

To go on every few seconds, `update` needs a message that sends itself again with `oxy.send_after`:

```blood
fn update(mut s: State, move msg: Msg) needs { oxy.WindowSys } {
    match move msg {
        .Slide(n) => s.slide = std.text.parse_u64(n) ?? 1
        .Next => {
            s.slide = s.slide % 3 + 1
            oxy.send_after(5000, Msg.Next)
        }
        _ => {}
    }
}
```

The 3 is the number of children. The first `Next` comes from somewhere else in `update`, such as the message that opens the page. Do not start it twice, because each one goes on forever.

## What it takes

| Name | What it does |
|---|---|
| `page` | the number of the child that shows |
| `children` | what it goes through |
| `onChange` | gets the number of the next one, as text |

## Its look

| Part | What it is |
|---|---|
| `.oxy-carousel` | everything |
| `.oxy-slide` | the child that shows |
| `.oxy-carousel-bar` | the arrows and the dots |
| `.oxy-dot` | a dot, also with `:checked` |
