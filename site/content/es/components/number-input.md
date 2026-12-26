# Number input

Un campo para un número, con un botón a cada lado que lo hace menor o mayor.

![Un número entre un menos y un más](pictures/number-input.png)

[code]

`onChange` recibe el número como texto, como `"3"`. Los botones se detienen en `min` y `max`. Lo que alguien escribe puede quedar fuera de esos límites, o ser un texto vacío, así que compruébalo en `update` antes de calcular con él:

[code]

## Pasos

![Un peso que avanza de medio en medio](pictures/number-input-step.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el número, como texto |
| `onChange` | recibe el nuevo número, como texto |
| `min`, `max` | dónde se detienen los botones. Sin ellos, siguen |
| `step` | cuánto avanza un botón. Si no lo escribes, es 1 |
| `size`, `variant`, `disabled` | lo mismo que en un [grupo de inputs](input-group.md) |

Pon `value`, `min`, `max`, `step`, `placeholder` y `ariaLabel` en las props y no después, porque los botones y el campo se crean a partir de ellos.

## Teclado

| Tecla | Qué hace |
|---|---|
| Up, Down | un paso más, o uno menos |

## Su aspecto

Es un [grupo de inputs](input-group.md) con la clase `.oxy-number`:

[code]
