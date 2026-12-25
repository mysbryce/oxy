# Log

Una lista que crece por el final, como los mensajes de un chat o la salida de un programa. Se queda en la línea más reciente.

![Una caja con las últimas líneas de una lista más larga](pictures/log.png)

[code]

Un registro es un `div` con `role: "log"` que se puede desplazar. Cuando llega una línea nueva, baja hasta ella. Si alguien ha subido para leer, se queda donde está hasta que esa persona vuelve al final.

Necesita dos cosas: `overflow: "auto"` y una altura. Para llenar el resto de la ventana, usa `flexGrow: 1.0` en lugar de `height`.

## Listas largas

La ventana dibuja todas las líneas, también las que nadie ve. Por eso, quita las más antiguas en `update` antes de que haya demasiadas:

[code]

Las líneas que vienen de otro hilo, como el de una conexión, llegan con [`oxy.send`](../messages.md#work-that-takes-long).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `role: "log"` | se queda en el final |
| `ariaLabel` | su nombre para un lector de pantalla |

## Su aspecto

Un registro no tiene aspecto propio. En un archivo de estilo es `[role=log]`.
