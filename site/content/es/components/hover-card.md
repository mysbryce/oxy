# Hover card

Más información sobre algo, mientras el ratón se queda encima.

![Una tarjeta pequeña debajo de un nombre](pictures/hover-card.png)

[code]

Aparece cuando el ratón lleva 0,3 segundos quieto sobre el nombre, y se queda mientras el ratón está sobre la tarjeta, así que se puede hacer clic en un enlace que tenga dentro.

El teclado no llega a ella. Por eso, pon en ella solo cosas que también se vean al hacer clic en el nombre. Para unas pocas palabras, basta con un [tooltip](tooltip.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `control` | el elemento sobre el que se queda el ratón |
| `children` | lo que hay en la tarjeta |
| `props` | para la tarjeta, como `width` |

## Su aspecto

La tarjeta es un `.oxy-popover`. Para otro aspecto, dale una clase propia:

[code]
