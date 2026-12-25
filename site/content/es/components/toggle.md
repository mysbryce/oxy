# Toggle

Un botón que se queda pulsado hasta que alguien lo vuelve a pulsar, como la negrita en un editor de texto.

![Un toggle activado, y uno desactivado](pictures/toggle.png)

[code]

El estado lo guarda la app. En `update`, inviértelo:

[code]

Para un ajuste que está activado o desactivado, un [interruptor](switch.md) dice más, porque se ven sus dos posiciones.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `text` | las palabras que lleva, y el primer argumento |
| `checked` | si está pulsado |
| `onClick` | el mensaje de cada pulsación |
| `size` | `small`, `large` o `icon`, como en un [botón](button.md) |
| `disabled` | lo desactiva |

## Su aspecto

[code]
