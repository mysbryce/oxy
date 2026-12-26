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

Para una función que puede fallar, usa `attempt` en lugar de `handle`. La promesa de la página se rechazará con el motivo.

## Otro sitio web junto a tu página

Muchos sitios web se niegan a estar en un `iframe`. `oxy.webview.View` muestra uno en una parte de la ventana, delante de la página. Solo puede contener los [sitios web](safety.md#websites) de tu lista, también cuando alguien pulsa un enlace. El sitio no puede acceder a tu página ni a tus funciones:

[code]

En el `match`, una función que puede fallar va en una clausura (closure) con `try`. La función que contiene el `match` también lleva `needs { oxy.webview.WebviewSys }`:

[code]

La vista no se mueve con la página. Deja un elemento vacío en su sitio y avisa a Blood cuando ese elemento se mueva:

[code]

Si la página se puede desplazar, o mueve el elemento de otra forma, llama también entonces a `place`.

Con `run`, la página envía un mensaje en lugar de llamar a una función, por ejemplo `Website(oxy.webview.Place)`, y `update` abre la vista. Para eso necesita `oxy.webview.WebviewSys`. Cuando la página se vuelve a cargar, el estado sigue ahí y la vista no, así que haz que la página envíe este mensaje cada vez que se carga.

`navigate` va a otra dirección, y `scroll` a un punto del sitio web. Si un menú de tu página tiene que quedar delante, usa `hide`, y después `show`. `close` cierra la vista, y también se cierra cuando la página se vuelve a cargar. Un enlace que pide una ventana propia, como los que llevan `target="_blank"`, no hace nada, ni en la vista ni en tu página. Para el navegador de la persona está `oxy.desktop.open_link`.

## Claro y oscuro

La página recibe la elección del sistema como `prefers-color-scheme`, igual que cualquier sitio web, y la barra de título también la sigue. En CSS, `light-dark()` tiene un color para cada caso:

[code]

Si tu página solo es oscura, pon `color_scheme: .Dark` en `oxy.Window` para que la barra de título también lo sea. `oxy.set_color_scheme`, en `update`, cambia las dos cosas mientras la app está abierta.

## Qué funciona

El webview es WebView2 en Windows y WebKitGTK en Linux, así que las funciones web más nuevas pueden variar un poco. Lo que la página guarda en `localStorage` sigue ahí la próxima vez. F12 abre las herramientas de desarrollo mientras creas la app, y nunca en la app que genera `oxy build`.
