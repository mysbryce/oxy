# Link

Parece un enlace de la web. Lo que hace lo decides tú.

![Un texto azul](pictures/link.png)

[code]

## Abre una página

`oxy.desktop.open_link` abre un sitio web en el navegador de la persona. Es una de las [funciones de escritorio](../desktop.md).

Para una página de la propia app, el mensaje cambia el estado, como con una [barra lateral](sidebar.md). Junto a otros botones, un [botón](button.md) con `variant: "link"` se ve igual y tiene la misma altura que los demás.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `text` | las palabras, y el primer argumento |
| `onClick` | el mensaje para un clic, Enter o Space |
| `title` | un [tooltip](tooltip.md), como la dirección |

## Su aspecto

[code]
