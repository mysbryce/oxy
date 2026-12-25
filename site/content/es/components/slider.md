# Slider

Un número que se elige moviendo un tirador, cuando el valor exacto no importa mucho.

![Un deslizador en cuarenta de cien](pictures/slider.png)

[code]

Es un `input` con `type: "range"`, como en HTML. `onChange` recibe el número como texto, también mientras el tirador se mueve.

## Pasos

![Un deslizador de cero a uno](pictures/slider-step.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el número, como texto |
| `onChange` | recibe el nuevo número, como texto |
| `min`, `max` | los dos extremos: 0 y 100 si no los escribes |
| `step` | cuánto avanza de una vez: 1 si no lo escribes |
| `ariaLabel` | su nombre para un lector de pantalla, cuando no está en un [field](field.md) |
| `disabled` | lo desactiva |

## Teclado

| Tecla | Qué hace |
|---|---|
| Right, Up | un paso más |
| Left, Down | un paso menos |
| Home, End | el valor menor y el mayor |

## Su aspecto

El tirador y la parte llena tienen el color del texto, y el resto de la línea el del fondo:

[code]
