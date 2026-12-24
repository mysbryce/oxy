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

## Tu propia barra de título

`title_bar: false` oculta la barra del sistema. La ventana se puede seguir moviendo, cambiando de tamaño y acoplando a un lado. Marca la parte que la mueve, y llama a `oxy.desktop.minimize`, `toggle_maximize` y `close` desde tus botones:

[code]

En una app nativa, `app-region: drag` en un archivo `.style` hace lo mismo.

## Una ventana transparente

Con `transparent: true`, lo que hay detrás de la ventana se ve allí donde la app no dibuja un fondo.

Las apps nativas en Linux todavía no tienen ninguna de las dos cosas, porque el paquete `ui` de Blood no permite cambiar su ventana en ese sistema. [examples/titlebar](https://github.com/mysbryce/oxy/tree/main/examples/titlebar) muestra ambas.
