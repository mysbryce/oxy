# Ventanas

`oxy.Window` describe una ventana. Solo son obligatorios `id` y `title`.

[code]

Esto funciona sin configurar nada:

- Si abres la app otra vez, aparece la ventana que ya está abierta.
- La ventana vuelve al mismo lugar y con el mismo tamaño. En Linux solo se recupera el tamaño.

## Abre otra ventana

[code]

Todas las ventanas muestran el mismo estado, y un cambio en una aparece al momento en las demás. También comparten el mismo `view` o la misma página, que mira el `id`:

| | Cómo lo sabe |
|---|---|
| Nativa | `if o.window == "settings" { ... }` en `view` |
| Webview | `if (oxy.window === "settings")` en la página |

Una página también puede ir a otro archivo: `location.replace("settings.html")`. La app termina cuando se cierra su primera ventana.

## Haz todo más grande

`zoom` en `oxy.Window` es el tamaño de todo lo que hay en la ventana, y `oxy.set_zoom` en `update` lo cambia mientras la app funciona:

[code]

Vale para todas las ventanas de la app. Oxy no lo guarda para el próximo inicio, así que guárdalo con tus ajustes. En una página es el zoom real del navegador: los eventos `resize`, `clientX` y `position: fixed` siguen siendo correctos, cosa que no pasa con `zoom` en CSS. Una página admite de 0.25 a 5, y una ventana nativa de 0.75 a 1.6.

## Tu propia barra de título

`title_bar: false` oculta la barra del sistema. La ventana se puede seguir moviendo, cambiando de tamaño y acoplando a un lado. Marca la parte que la mueve, y llama a `oxy.desktop.minimize`, `toggle_maximize` y `close` desde tus botones:

[code]

En una app nativa, `app-region: drag` en un archivo `.style` hace lo mismo.

El botón que agranda la ventana necesita otro dibujo mientras la ventana ocupa toda la pantalla. `oxy.on_maximize` envía un mensaje con cada cambio, también cuando alguien arrastra la ventana hasta el borde superior de la pantalla:

[code]

Con `serve` no hay mensajes. En ese caso, consulta `oxy.desktop.is_maximized()` en una función de la página después de cada evento `resize`.

## Una ventana transparente

Con `transparent: true`, lo que hay detrás de la ventana se ve allí donde la app no dibuja un fondo.

Las apps nativas en Linux todavía no tienen ninguna de las dos cosas, porque el paquete `ui` de Blood no permite cambiar su ventana en ese sistema. [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar) muestra ambas.
