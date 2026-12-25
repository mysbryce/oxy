# Menu

Un botón que abre una lista de cosas que se pueden hacer.

![Un menú abierto con teclas y una línea](pictures/menu.png)

[code]

El primer argumento es lo que lo abre, y el segundo tiene sus líneas. Se abre y se cierra solo, así que la app no necesita ningún mensaje para eso. Un `hr` separa las líneas, y un `span` es el título de las que tiene debajo.

## Un mensaje para todas las líneas

Con un `onChange` en el menú, este recibe el `value` de la línea que alguien elige. `checked` marca una línea.

![Un menú con un título y una línea elegida](pictures/menu-value.png)

[code]

## Otros menús

| Para | Usa |
|---|---|
| un clic con el botón derecho del ratón | un [menú contextual](context-menu.md) |
| File, Edit y View en una fila | una [barra de menús](menubar.md), o el menú del sistema de las [funciones de escritorio](../desktop.md) |
| cualquier cosa que no sean líneas | un [popover](popover.md) |

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `control` | el botón que lo abre |
| `items` | sus líneas: `button`, `hr` y `span` |
| `onChange` | recibe el `value` de una línea |
| `disabled` | en una línea, la desactiva |

Las props que van después, como `.width(260.0)`, son para el panel.

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | lo abre, y elige una línea |
| Up, Down, Home, End | recorren las líneas |
| Escape | lo cierra |

## Su aspecto

`.oxy-menu` es el panel, también el de un [select](select.md):

[code]
