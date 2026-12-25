# Alert dialog

Una pregunta que necesita respuesta antes de que pase cualquier otra cosa.

![Una pregunta con dos botones](pictures/alert-dialog.png)

[code]

Un clic fuera no lo cierra, así que nadie responde sin querer. Escribe primero el botón seguro, porque el primero recibe el teclado. Y di en los botones lo que pasa: "Delete it" es más claro que "Yes".

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `title` | la pregunta |
| `text` | lo que pasa entonces |
| `open` | si se muestra |
| `children` | los botones, con el seguro primero |
| `onClose` | el mensaje para la tecla Escape |

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | pasa al siguiente botón |
| Escape | envía `onClose` |

## Su aspecto

[code]
