# Tooltip

Unas pocas palabras sobre un elemento, mientras el ratón está encima.

![Una etiqueta oscura encima de un botón](pictures/tooltip.png)

[code]

Es la prop `title`, como en HTML, y funciona en cualquier elemento, también en un texto o en una fila de una tabla.

Quien no usa ratón nunca lo ve. Así que úsalo para algo que ayuda, y no para algo que haya que saber. Un botón que solo tiene un símbolo necesita además un `ariaLabel`, que es lo que dice un lector de pantalla.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `title` | las palabras |

Para más de una línea, usa una [hover card](hover-card.md).

## Su aspecto

[code]
