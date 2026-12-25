# Input OTP

A field for a short code, with a box for each letter or digit.

![Six boxes, and three of them have a digit](pictures/input-otp.png)

```blood
o.input_otp(6, .{ value: s.code.clone(), ariaLabel: "Code" }).onChange(Msg.Code)
```

The first argument is how long the code is. People can paste a code in one go, and spaces and hyphens in it do not count. When the last character is there, `update` can check it at once:

```blood
fn update(mut s: State, move msg: Msg) {
    match move msg {
        .Code(code) => {
            s.code = move code
            if s.code.len() == 6 { s.busy = true }
        }
        _ => {}
    }
}
```

## What it takes

| Name | What it does |
|---|---|
| `length` | how many boxes it has, and the first argument |
| `value` | what is in them so far |
| `onChange` | gets the whole code so far, never more than `length` |
| `ariaLabel` | its name for a screen reader, when it is not in a [field](field.md) |
| `disabled` | turns it off |

## Its look

```css
.oxy-otp > span { border-radius: 20px }
.oxy-otp > span:checked { border-color: plum }
```

`:checked` is the box that is next.
