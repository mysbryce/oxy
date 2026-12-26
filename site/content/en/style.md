# Style a native window

A `.style` file says how the elements look. It is written like CSS and knows the part of it that a desktop app needs. `oxy` reads every `.style` file in the app's folder.

```css
.card { padding: 20px; gap: 12px; background: var(--raised); border-radius: 8px }
.card button.quiet:hover { background: var(--secondary-hover) }
input[type="checkbox"]:checked { background: oklch(0.6 0.2 260) }
```

A mistake stops `oxy dev` and `oxy build`, and they say in which line it is.

## Selectors

| Write | For |
|---|---|
| `button`, `.card`, `#save` | a tag, a class, an id |
| `[variant=outline]`, `[type=...]`, `[role=...]`, `[size=...]`, `[side=...]`, `[orientation=...]` | a prop |
| `:hover`, `:active`, `:checked`, `:disabled` | a state |
| `:first-child`, `:last-child` | the first or the last one in its parent |
| `.card p`, `.card > p` | inside, directly inside |
| `h1, h2` | both |

`body` is the window.

## Names

| For | Names |
|---|---|
| Place | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow`, `content-visibility` |
| Size | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height`, `aspect-ratio` |
| Look | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| Text | `font-family`, `font-size`, `font-weight`, `text-align` |
| Window | `app-region: drag` for a part that moves the window |

Sizes are in `px`. For `width` and `height`, `100%` is all the space there is, and `fit-content` is as much as the content needs. `padding` and `border-radius` take one to four sizes, and each side and corner has a name too, such as `padding-left` and `border-top-left-radius`. `aspect-ratio: 16 / 9` makes the height from the width, or the width from the height if only that has a size. In Blood it is a number: `.aspectRatio(16.0 / 9.0)`. A picture is stretched to that shape. `overflow` is `auto` to scroll, or `hidden` to cut off what does not fit. `content-visibility: auto` is for the rows of a [long list](native.md#lists). Colors are written in any way that CSS has: hex, `rgb()`, `hsl()`, `oklch()` or a name.

## Which rule wins

Oxy's own theme is the weakest, then come your style files, then the props of the element itself. So `.background("red")` on an element is always red.

## Light and dark

A window is light or dark, as the person has set it for all apps in the system. Oxy's theme has colors for both. When your app should always be one of them, set `color_scheme` in `oxy.Window` to `.Light` or `.Dark`. To offer the choice in the app, call `oxy.set_color_scheme(.Dark)` in `update`.

![A light window with a form, a chart and a calendar](pictures/home-light.png)

The theme's colors have names that your style files can use. They change with the window:

```css
.card { background: var(--raised); color: var(--text) }
.card p { color: var(--text-muted) }
```

| Name | For |
|---|---|
| `--surface`, `--raised`, `--hover` | the window, what lies on it, and what is under the mouse |
| `--text`, `--text-muted` | text, and less important text |
| `--divider`, `--control-border` | lines, and the edges of controls |
| `--primary`, `--primary-hover`, `--primary-pressed`, `--on-primary` | the main button, and the text on it |
| `--secondary`, `--secondary-hover` | quiet buttons |
| `--selection` | the chosen line in a menu |
| `--accent`, `--accent-soft` | links and marks |
| `--danger`, `--danger-hover`, `--danger-pressed`, `--danger-text` | what somebody cannot undo, and errors |
| `--shadow` | shadows |
| `--chart-1` … `--chart-8` | the parts of a chart |

Change one in `body`, and everything that uses it changes too, also Oxy's own components. Names of your own work in the same way. What is in `@media` counts only for a light or a dark window:

```css
body { --primary: #7A1FA2; --primary-hover: #9C27B0; --brand: #F5E9FA }
@media (prefers-color-scheme: light) {
  body { --brand: #4A0072 }
  .card { border-color: var(--brand) }
}
```

A prop takes these names as well: `.background("var(--raised)")`.

> [!NOTE]
> On Linux, a native app asks the desktop only when it uses `oxy.desktop`, as every new app from `oxy create` does. Without it, the window is dark.

## Fonts

Put the file in the app's folder and name it once. `oxy build` packs it.

```css
@font-face { font-family: Doto; font-weight: 900; src: url("fonts/Doto-Black.ttf") }
h1 { font-family: Doto }
```

`monospace` is the system's font for code. Without a `font-family`, text has the system's normal font.

## From right to left

Arabic, Hebrew and Persian start at the right. With `dir: "rtl"` on the first element, the whole window does too. On another element, it is only for what is in it.

```blood
o.div(.{ dir: if s.arabic { "rtl" } else { "ltr" } }, [...])
```

Rows, menus, sliders, the arrow keys and Oxy's own theme turn around. In your style files, `left` stays left, as in CSS. Charts and `code` always go from left to right.

> [!WARNING]
> Blood does not write these languages correctly yet. On Windows, the letters are in the wrong order, and on Linux they are when a text also has numbers or Latin letters, or more than one line. Until Blood corrects it ([blood#2076](https://github.com/anomalyco/blood/issues/2076), [blood#2487](https://github.com/anomalyco/blood/issues/2487)), only the layout is ready.

## Set by the system

The ring around the focused control has the color of its text. An empty text field without a `placeholder` shows its name.
