# Navigation menu

Los sitios principales de una app en una fila. Algunos abren un panel con enlaces.

![Un panel abierto con tres enlaces](pictures/navigation-menu.png)

[code]

Un `o.navigation_item` abre un panel, y un botón va directamente a su sitio. Mientras hay un panel abierto, basta con mover el ratón al nombre siguiente para abrir ese.

## Lo que recibe

| Parte | Lo que recibe |
|---|---|
| `navigation_menu` | la lista de sus elementos |
| `navigation_item` | sus palabras, y los enlaces de su panel |
| `navigation_link` | un título, una línea que lo explica, y después `onClick` |

Un clic en un enlace cierra el panel. Para las páginas de una app con muchos sitios, una [barra lateral](sidebar.md) los muestra todos a la vez.

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | abre el panel, y va a un enlace |
| Up, Down | recorren los enlaces |
| Left, Right | abren el panel anterior o el siguiente |
| Escape | cierra el panel |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-navigation` | la fila |
| `.oxy-navigation-panel` | lo que se abre debajo de un elemento |
| `.oxy-navigation-link` | un enlace con sus dos líneas |
