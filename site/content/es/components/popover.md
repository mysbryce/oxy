# Popover

Cualquier cosa en un panel pequeño junto a un botón.

![Un panel con un interruptor y un deslizador](pictures/popover.png)

[code]

El primer argumento es lo que lo abre. Se cierra con Escape, o con un clic fuera, y la app no necesita ningún mensaje para ninguna de las dos cosas. Cuando no hay espacio debajo del botón, el panel queda encima.

Un clic en algo del panel no lo cierra. Para una lista de cosas que se pueden hacer, usa un [menú](menu.md), y para mostrar algo mientras el ratón se queda sobre un nombre, una [hover card](hover-card.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `control` | el botón que lo abre |
| `children` | lo que hay en el panel |
| `props` | para el panel, como `width`. Si no lo escribes, es 280 |

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | lo abre, y su primer control recibe el teclado |
| Tab | recorre los controles que contiene |
| Escape | lo cierra |

## Su aspecto

[code]
