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
| Posición | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow` |
| Tamaño | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height` |
| Aspecto | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| Texto | `font-family`, `font-size`, `font-weight`, `text-align` |
| Ventana | `app-region: drag` para la parte que mueve la ventana |

Los tamaños van en `px`. En `width` y `height`, `100%` es todo el espacio que hay, y `fit-content` es lo que necesita el contenido. `padding` y `border-radius` admiten de uno a cuatro tamaños, y cada lado y cada esquina tiene también su nombre, como `padding-left` y `border-top-left-radius`. `overflow` es `auto` para poder desplazarse, o `hidden` para cortar lo que no cabe. Los colores se escriben de cualquier forma que admita CSS: hexadecimal, `rgb()`, `hsl()`, `oklch()` o un nombre.

## Qué regla gana

El tema de Oxy es lo más débil, luego vienen tus archivos de estilo y por último las props del propio elemento. Por eso `.background("red")` en un elemento siempre es rojo.

## Fuentes

Pon el archivo en la carpeta de la app y dale nombre una sola vez. `oxy build` lo empaqueta.

[code]

`monospace` es la fuente del sistema para código. Sin `font-family`, el texto usa la fuente normal del sistema.

## Lo que decide el sistema

El anillo alrededor del control que tiene el foco es del color de su texto. Un campo de texto vacío sin `placeholder` muestra su nombre.
