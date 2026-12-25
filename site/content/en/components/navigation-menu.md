# Navigation menu

The main places of an app in a row. Some of them open a panel with links.

![An open panel with three links](pictures/navigation-menu.png)

```blood
o.navigation_menu([
    o.navigation_item("Learn", [
        o.navigation_link("First app", "A window with a counter.").onClick(.Open),
        o.navigation_link("Components", "Everything that is ready.").onClick(.More),
        o.navigation_link("Style", "Colors, sizes and fonts.").onClick(.Copy),
    ]),
    o.navigation_item("Tools", [
        o.navigation_link("Command line").onClick(.Open),
    ]),
    o.button("News").onClick(.News),
])
```

An `o.navigation_item` opens a panel, and a button goes to its place at once. While a panel is open, the mouse only has to move to the next name to open that one.

## What it takes

| Part | What it takes |
|---|---|
| `navigation_menu` | the list of its items |
| `navigation_item` | its words, and the links in its panel |
| `navigation_link` | a title, a line about it, and then `onClick` |

A click on a link closes the panel. For the pages of an app with many places, a [sidebar](sidebar.md) shows all of them at once.

## Keyboard

| Key | What it does |
|---|---|
| Enter, Space | opens the panel, and goes to a link |
| Up, Down | go through the links |
| Left, Right | open the panel before or after this one |
| Escape | closes the panel |

## Its look

| Part | What it is |
|---|---|
| `.oxy-navigation` | the row |
| `.oxy-navigation-panel` | what opens below an item |
| `.oxy-navigation-link` | a link with its two lines |
