# Menubar

A row of menus, such as File and Edit.

![Three names, and the first menu is open](pictures/menubar.png)

```blood
o.menubar([
    o.menu(o.button("File"), [
        o.button("New").child(o.kbd("Ctrl+N")).onClick(.New),
        o.button("Open").child(o.kbd("Ctrl+O")).onClick(.Open),
    ]),
    o.menu(o.button("Edit"), [o.button("Copy").onClick(.Copy)]),
    o.menu(o.button("Help"), [o.button("Guide").onClick(.More)]),
])
```

It is for a window with its [own title bar](../windows.md), or for one part of an app, such as an editor. Every other window has a place for the system's own menu, and `oxy.desktop.set_menu` fills it. See the [desktop features](../desktop.md).

While a menu is open, the mouse only has to move to the next name to open that one.

## What it takes

A `menubar` takes a list of [menus](menu.md). `ariaLabel` is its name for a screen reader.

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens a menu |
| Left, Right | open the menu before or after this one |
| Up, Down, Home, End | go through the lines |
| Escape | closes it |

## Its look

```css
.oxy-menubar { gap: 0; background: #0a0a14 }
.oxy-menubar > button { border-radius: 0 }
```
