# Kbd

A key that people can press, such as in a menu or a text.

![Three keys](pictures/kbd.png)

```blood
o.kbd("Ctrl+S")
o.kbd("Esc")
o.kbd("F12")
```

## In a menu or a button

![A button with a key after its text](pictures/kbd-button.png)

```blood
o.button("Search", .{ variant: "outline" })
    .child(o.kbd("Ctrl+K"))
    .onClick(.More)
```

It only shows the key. To make the key work, use a shortcut from the [desktop features](../desktop.md).

## Code

`code` is for a name or a command in a text, in a font where all letters are equally wide:

![The words oxy dev on a dark background](pictures/kbd-code.png)

```blood
o.code("oxy dev")
```

## Its look

```css
kbd { border-radius: 0; color: white }
code { color: plum }
```
