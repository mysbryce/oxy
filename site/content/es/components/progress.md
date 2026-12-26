# Progress

Cuánto ha avanzado algo. Cuando nadie sabe cuánto va a tardar, usa un [spinner](spinner.md).

![Una barra llena al sesenta por ciento](pictures/progress.png)

[code]

`value` es un número como texto. Va de 0 a 100, salvo que `min` y `max` digan otra cosa.

## Con palabras

![Un archivo con su tamaño y una barra debajo](pictures/progress-words.png)

[code]

Una tarea en otro hilo envía cuánto ha avanzado con `oxy.send`, como en [Estado y mensajes](../messages.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | cuánto ha avanzado, como texto |
| `min`, `max` | los dos extremos: 0 y 100 si no los escribes |
| `ariaLabel` | de qué se trata, para un lector de pantalla |

## Su aspecto

La parte llena tiene el color del texto:

[code]
