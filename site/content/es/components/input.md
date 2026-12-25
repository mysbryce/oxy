# Input

Un campo para una línea de texto.

![Un campo vacío con un placeholder, y uno con un texto](pictures/input.png)

[code]

El texto lo guarda la app. `onChange` recibe el nuevo después de cada tecla, y a continuación el campo muestra lo que hay en `value`. Así, `update` también puede cambiarlo, por ejemplo para quitar los espacios:

[code]

## Con un nombre

Todo campo necesita un nombre, porque el placeholder desaparece con la primera letra. Un [field](field.md) muestra uno encima, y `ariaLabel` es solo para un lector de pantalla.

![Un nombre encima de un campo](pictures/input-field.png)

[code]

## Desactivado

![Un campo que no se puede cambiar](pictures/input-off.png)

[code]

## Otros tipos

| Tipo | Qué es |
|---|---|
| `text` | este, también cuando no escribes ningún tipo |
| `number` | un campo para un número. El [campo numérico](number-input.md) tiene además botones |
| `checkbox` | una [casilla](checkbox.md), o un [interruptor](switch.md) con `role: "switch"` |
| `radio` | un botón de un [grupo de botones de opción](radio-group.md) |
| `range` | un [deslizador](slider.md) |

Todavía no hay un campo de varias líneas. Antes tiene que admitirlo Blood ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el texto que contiene |
| `onChange` | recibe el nuevo texto. Sin él, el campo solo muestra el texto |
| `placeholder` | un texto pálido mientras está vacío |
| `ariaLabel` | su nombre para un lector de pantalla, cuando no tiene otro |
| `variant` | `danger` dibuja un borde rojo |
| `disabled` | lo desactiva |

## Su aspecto

[code]
