# Style a native window

A `.style` file says how the elements look. It is written like CSS and knows the part of it that a desktop app needs. `oxy` reads every `.style` file in the app's folder.

```css
.card { padding: 20px; gap: 12px; background: #0F1114; border-radius: 8px }
.card button.quiet:hover { background: slategray }
input[type="checkbox"]:checked { background: oklch(0.6 0.2 260) }
```

A mistake stops `oxy dev` and `oxy build`, and they say in which line it is.

## Selectors

| Write | For |
|---|---|
| `button`, `.card`, `#save` | a tag, a class, an id |
| `[variant=outline]`, `[type=...]`, `[role=...]`, `[size=...]`, `[side=...]` | a prop |
| `:hover`, `:active`, `:checked`, `:disabled` | a state |
| `.card p`, `.card > p` | inside, directly inside |
| `h1, h2` | both |

`body` is the window.

## Names

| For | Names |
|---|---|
| Place | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow` |
| Size | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height` |
| Look | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| Text | `font-family`, `font-size`, `font-weight`, `text-align` |
| Window | `app-region: drag` for a part that moves the window |

Sizes are in `px`, and `100%` works for `width` and `height`. Colors are written in any way that CSS has: hex, `rgb()`, `hsl()`, `oklch()` or a name.

## Which rule wins

Oxy's own theme is the weakest, then come your style files, then the props of the element itself. So `.background("red")` on an element is always red.

## Fonts

Put the file in the app's folder and name it once. `oxy build` packs it.

```css
@font-face { font-family: Doto; font-weight: 900; src: url("fonts/Doto-Black.ttf") }
h1 { font-family: Doto }
```

`monospace` is the system's font for code. Without a `font-family`, text has the system's normal font.

## Set by the system

The ring around the focused control has the color of its text. An empty text field without a `placeholder` shows its name.
