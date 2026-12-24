# Estado y mensajes

Una app de Oxy tiene tres partes, sea cual sea su front end. El **estado** es un struct con todo lo que la app sabe. Un **mensaje** dice qué ha pasado. `update` recibe el estado y un mensaje, y cambia el estado.

[code]

Después de cada mensaje, la ventana muestra el nuevo estado. Nunca cambias la ventana directamente.

## Empieza con un estado

`run` recibe el primer estado. Para conservar algo hasta la próxima vez, guárdalo en `update` y cárgalo en `main`:

[code]

## Envía un mensaje desde tu código

| Llamada | Qué hace |
|---|---|
| `oxy.send(Msg.Start)` | envía el mensaje después del actual |
| `oxy.send_after(1000, Msg.Tick)` | lo envía un segundo más tarde |

Para lo que la app hace al arrancar, llama a `oxy.send` en `main`, antes de `run`. Un reloj se envía a sí mismo el siguiente `Tick` cada vez que recibe uno.

## Una app, los dos front ends

`oxy.native.run` y `oxy.webview.run` reciben la misma ventana, el mismo estado y el mismo `update`. Solo cambia la última parte: un `view` y un estilo, o una página. Por eso una misma app puede tener los dos, como en [examples/counter](https://github.com/mysbryce/oxy/tree/main/examples/counter).

Mientras `update` se ejecuta, la ventana no responde. Haz que termine pronto.
