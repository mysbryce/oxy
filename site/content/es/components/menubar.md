# Menubar

Una fila de menús, como File y Edit.

![Tres nombres, y el primer menú está abierto](pictures/menubar.png)

[code]

Es para una ventana con su [propia barra de título](../windows.md), o para una parte de una app, como un editor. Las demás ventanas tienen un sitio para el menú del propio sistema, y `oxy.desktop.set_menu` lo rellena. Consulta las [funciones de escritorio](../desktop.md).

Mientras hay un menú abierto, basta con mover el ratón al nombre siguiente para abrir ese.

## Lo que recibe

Un `menubar` recibe una lista de [menús](menu.md). `ariaLabel` es su nombre para un lector de pantalla.

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | abre un menú |
| Left, Right | abren el menú anterior o el siguiente |
| Up, Down, Home, End | recorren las líneas |
| Escape | lo cierra |

## Su aspecto

[code]
