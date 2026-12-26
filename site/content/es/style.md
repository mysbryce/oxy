# Da estilo a una ventana nativa

Un archivo `.style` define el aspecto de los elementos. Se escribe como CSS y admite la parte que necesita una app de escritorio. `oxy` lee todos los archivos `.style` de la carpeta de la app.

[code]

Un error detiene `oxy dev` y `oxy build`, que indican en qué línea está.

## Selectores

| Escribe | Para |
|---|---|
| `button`, `.card`, `#save` | una etiqueta, una clase, un id |
| `[variant=outline]`, `[type=...]`, `[role=...]`, `[size=...]`, `[side=...]`, `[orientation=...]` | una prop |
| `:hover`, `:active`, `:checked`, `:disabled` | un estado |
| `:first-child`, `:last-child` | el primero o el último dentro de su padre |
| `.card p`, `.card > p` | dentro, directamente dentro |
| `h1, h2` | ambos |

`body` es la ventana.

## Nombres

| Para | Nombres |
|---|---|
| Posición | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow`, `content-visibility` |
| Tamaño | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height`, `aspect-ratio` |
| Aspecto | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| Texto | `font-family`, `font-size`, `font-weight`, `text-align` |
| Ventana | `app-region: drag` para la parte que mueve la ventana |

Los tamaños van en `px`. En `width` y `height`, `100%` es todo el espacio que hay, y `fit-content` es lo que necesita el contenido. `padding` y `border-radius` admiten de uno a cuatro tamaños, y cada lado y cada esquina tiene también su nombre, como `padding-left` y `border-top-left-radius`. `aspect-ratio: 16 / 9` calcula la altura a partir de la anchura, o la anchura a partir de la altura si solo esta tiene un tamaño. En Blood es un número: `.aspectRatio(16.0 / 9.0)`. Una imagen se estira hasta tener esa forma. `overflow` es `auto` para poder desplazarse, o `hidden` para cortar lo que no cabe. `content-visibility: auto` es para las filas de una [lista larga](native.md#lists). Los colores se escriben de cualquier forma que admita CSS: hexadecimal, `rgb()`, `hsl()`, `oklch()` o un nombre.

## Qué regla gana

El tema de Oxy es lo más débil, luego vienen tus archivos de estilo y por último las props del propio elemento. Por eso `.background("red")` en un elemento siempre es rojo.

## Claro y oscuro

Una ventana es clara u oscura según lo que la persona haya elegido en el sistema. El tema de Oxy tiene colores para las dos. Si tu aplicación debe ser siempre de una forma, pon `.Light` o `.Dark` en `color_scheme`, dentro de `oxy.Window`. Para que se pueda elegir en la aplicación, llama a `oxy.set_color_scheme(.Dark)` en `update`.

![Una ventana clara con un formulario, un gráfico y un calendario](pictures/home-light.png)

Los colores del tema tienen nombres que puedes usar en tus archivos de estilo. Cambian con la ventana:

[code]

| Nombre | Para |
|---|---|
| `--surface`, `--raised`, `--hover` | la ventana, lo que está encima y lo que está bajo el ratón |
| `--text`, `--text-muted` | el texto y el texto menos importante |
| `--divider`, `--control-border` | las líneas y los bordes de los controles |
| `--primary`, `--primary-hover`, `--primary-pressed`, `--on-primary` | el botón principal y su texto |
| `--secondary`, `--secondary-hover` | los botones discretos |
| `--selection` | la línea elegida en un menú |
| `--accent`, `--accent-soft` | los enlaces y las marcas |
| `--danger`, `--danger-hover`, `--danger-pressed`, `--danger-text` | lo que no se puede deshacer y los errores |
| `--shadow` | las sombras |
| `--chart-1` … `--chart-8` | las partes de un gráfico |

Cambia uno en `body` y cambiará todo lo que lo usa, también los componentes de Oxy. Tus propios nombres funcionan igual. Lo que está en `@media` solo vale para una ventana clara o para una oscura:

[code]

Una propiedad también acepta estos nombres: `.background("var(--raised)")`.

> [!NOTE]
> En Linux, una aplicación nativa solo pregunta al escritorio si usa `oxy.desktop`, como todas las que crea `oxy create`. Sin él, la ventana es oscura.

## Fuentes

Pon el archivo en la carpeta de la app y dale nombre una sola vez. `oxy build` lo empaqueta.

[code]

`monospace` es la fuente del sistema para código. Sin `font-family`, el texto usa la fuente normal del sistema.

## De derecha a izquierda

El árabe, el hebreo y el persa empiezan por la derecha. Con `dir: "rtl"` en el primer elemento, toda la ventana también. En otro elemento, solo afecta a lo que tiene dentro.

[code]

Las filas, los menús, los deslizadores, las flechas del teclado y el tema de Oxy se dan la vuelta. En tus archivos de estilo, `left` sigue siendo la izquierda, como en CSS. Los gráficos y `code` van siempre de izquierda a derecha.

> [!WARNING]
> Blood todavía no escribe bien estos idiomas. En Windows las letras salen en el orden equivocado, y en Linux también si el texto tiene números o letras latinas, o más de una línea. Hasta que Blood lo corrija ([blood#2076](https://github.com/anomalyco/blood/issues/2076), [blood#2487](https://github.com/anomalyco/blood/issues/2487)), solo está listo el diseño de la ventana.

## Lo que decide el sistema

El anillo alrededor del control que tiene el foco es del color de su texto. Un campo de texto vacío sin `placeholder` muestra su nombre.
