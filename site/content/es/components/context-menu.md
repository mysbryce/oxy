# Context menu

Un menú que se abre donde se hace clic con el botón derecho del ratón.

![Un menú sobre una caja](pictures/context-menu.png)

[code]

El primer argumento es el elemento al que pertenece, como una fila de una tabla o una página entera. El segundo tiene sus líneas, que son las mismas que en un [menú](menu.md).

El teclado no llega a él, y mucha gente nunca prueba el botón derecho. Así que lo que contiene debe estar también en otro sitio, como en un [menú](menu.md) o en el menú de la propia app.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `area` | el elemento en el que se hace clic |
| `items` | sus líneas: `button`, `hr` y `span` |
| `onChange` | recibe el `value` de una línea |

## Su aspecto

Es un `.oxy-menu`, como todo [menú](menu.md). Para un solo sitio, dale una clase:

[code]
