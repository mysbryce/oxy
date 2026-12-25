# Tabs

A row of names, of which one is open. The app shows what belongs to it below.

![Three tabs, and the text of the first one](pictures/tabs.png)

```blood
o.tabs(.{ value: s.tab.clone() }, [
    o.tab("account", "Account"),
    o.tab("team", "Team"),
    o.tab("billing", "Billing"),
]).onChange(Msg.Tab)
match s.tab {
    "team" => o.p("Everybody who can open this project.")
    "billing" => o.p("Your plan and your invoices.")
    _ => o.p("Your name and your password.")
}
```

A tab takes its `value` and its words. The tabs do not know what they open, so the `match` can be anywhere in the window.

## As wide as the window

![Tabs that share the whole width](pictures/tabs-wide.png)

```blood
o.tabs(.{ value: s.tab.clone() }, [
    o.tab("account", "Account").flexGrow(1.0),
    o.tab("team", "Team").flexGrow(1.0),
]).onChange(Msg.Tab)
```

## What it takes

| Name | What it does |
|---|---|
| `value` | the `value` of the open tab |
| `onChange` | gets the `value` of the next one |

For the pages of a whole app, use a [sidebar](sidebar.md) or a [navigation menu](navigation-menu.md).

## Keyboard

| Key | What it does |
|---|---|
| Tab | goes to the next name |
| Space, Enter | opens it |

## Its look

```css
.oxy-tabs { background: transparent; border-radius: 0 }
.oxy-tabs button:checked { background: transparent; color: plum }
```
