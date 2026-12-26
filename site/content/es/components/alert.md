# Alert

Algo que conviene leer antes de seguir. Se queda en la página.

![Un aviso, y uno rojo con un botón](pictures/alert.png)

[code]

Para un mensaje que se va solo, usa un [toast](toast.md). Para una pregunta que necesita respuesta ahora, usa un [diálogo de alerta](alert-dialog.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `title` | la primera línea |
| `text` | la segunda |
| `variant` | `danger` es para lo que ha ido mal, y tiene otro símbolo |
| `children` | lo que va después del texto, como un botón |

## Su aspecto

[code]

Dentro de él, `.oxy-title` es la primera línea.
