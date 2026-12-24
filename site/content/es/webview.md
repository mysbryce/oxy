# Muestra una página web

Una app con webview muestra tu página en el webview que el sistema ya trae, y por eso ocupa poco. La página habla con Blood a través de un solo objeto, `oxy`.

## Muestra el estado

`oxy.onState` ejecuta tu función ahora y después de cada cambio:

[code]

Devuelve una función que lo detiene. Pon el texto del estado en la página con `textContent`, nunca con `innerHTML`, porque alguien podría escribir HTML.

## Envía un mensaje

[code]

La página solo puede enviar los mensajes de tu enum. Todo lo demás se rechaza.

## Llama a funciones

Algunas páginas guardan su propio estado y solo necesitan respuestas. En ese caso, usa `oxy.webview.serve` en lugar de `run`. La página solo puede llamar a las funciones cuyos nombres están en el `match`:

[code]

[code]

Para una función que puede fallar, usa `attempt` en lugar de `handle`. La promesa de la página fallará con el motivo.

## Qué funciona

El webview es WebView2 en Windows y WebKitGTK en Linux, así que las funciones web más nuevas pueden variar un poco. Lo que la página guarda en `localStorage` sigue ahí la próxima vez. F12 abre las herramientas de desarrollo mientras creas la app, y nunca en la app que genera `oxy build`.
