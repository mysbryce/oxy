# Form

Varios campos que van juntos. Al pulsar Enter en un campo de texto, se envía el formulario.

![Dos campos y, debajo, los botones Cancel y Save](pictures/form.png)

[code]

`Save` no tiene un mensaje propio, así que envía el del formulario. `Cancel` sí tiene uno, y envía ese. Lo que alguien ha escrito ya está en tu estado, porque cada `onChange` lo ha puesto ahí. Por eso `Save` no lleva nada, y `update` decide qué pasa después:

[code]

## Un solo campo

Un formulario no tiene que parecerlo. Así envía un chat un mensaje con Enter:

![Un campo para un mensaje, con el botón Send al lado](pictures/form-one.png)

[code]

Para vaciar el campo después, pon su texto a `""` en `update`.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `onSubmit` | el mensaje para Enter y para un botón sin mensaje |
| `type: "button"` | en un botón del formulario: el botón no hace nada con el formulario |
| `flexDirection` | `row` pone todo en una fila |

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter en un campo de texto | envía el formulario, salvo si el botón que lo envía está desactivado |
| Enter o Space en un botón | pulsa el botón |

## Su aspecto

Un `form` no tiene aspecto propio, salvo un espacio de 12 puntos entre las partes. En un archivo de estilo, su nombre es `form`.
