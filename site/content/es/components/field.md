# Field

Pone un nombre encima de un control, y debajo una ayuda o lo que está mal.

![Un campo para un nombre, con una ayuda debajo](pictures/field.png)

[code]

El nombre es también lo que un lector de pantalla dice del control, así que el control no necesita `ariaLabel`. Funciona con todos los controles de estas páginas, también con un [grupo](input-group.md) o un [selector de fecha](date-picker.md).

## Algo está mal

El cuarto argumento es el error. Mientras está vacío, no se muestra nada. Si no, aparece en rojo debajo del control. El borde de un input, un select, un [grupo de inputs](input-group.md) o un [campo numérico](number-input.md) también se pone rojo.

![Un campo con un borde rojo, y un texto rojo debajo](pictures/field-error.png)

[code]

## El control a la derecha

![Un ajuste con un interruptor a su derecha](pictures/field-horizontal.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `label` | el nombre encima del control |
| `control` | un [input](input.md), un [select](select.md) o cualquier otro control |
| `help` | una línea debajo, o `""` |
| `error` | lo que está mal, o `""` |
| `orientation` | `horizontal` pone el control a la derecha |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-field` | el campo entero |
| `.oxy-field .oxy-title` | su nombre |
| `.oxy-error` | lo que está mal |
| `input[variant=danger]` | un input con un error |
