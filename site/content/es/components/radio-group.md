# Radio group

Unas pocas respuestas de las que se elige una. Se ven todas a la vez.

![Tres tamaños, y está elegido el mediano](pictures/radio-group.png)

[code]

Para más de unas cinco respuestas, un [select](select.md) ocupa menos espacio.

## Como tarjetas

![Dos planes con un borde y una segunda línea](pictures/radio-group-card.png)

[code]

## En una fila

![Tres respuestas una al lado de otra](pictures/radio-group-row.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el `value` del `radio` elegido |
| `onChange` | recibe el `value` del siguiente |
| `disabled` | desactiva el grupo entero |

Un `radio` recibe su `value`, sus palabras, y después `variant`, `disabled` y una segunda línea, como una [casilla](checkbox.md).

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | pasa a la siguiente respuesta |
| Space, Enter | la elige |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-radio-group` | la lista entera |
| `.oxy-choice` | una respuesta con sus palabras, también con `:checked` |
| `input[type=radio]` | el círculo |
