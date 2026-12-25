# Carpetas de una app

`oxy create` da las mismas carpetas a todas las apps. Quien conoce una app se orienta en la siguiente.

## Una app nativa

[code]

## Una app con webview

Aquí la página ocupa el lugar de `view/`. Tiene su propia carpeta, porque es un proyecto web normal:

[code]

[Con Vite](web-tools.md), `src-webview/` contiene los archivos del framework.

## Cuando la app crece

| Lo que añades | Dónde va |
|---|---|
| una parte de la ventana, como los ajustes | `view/settings.blood`, y su aspecto en `view/settings.style` |
| algo nuevo que la app debe saber | un archivo para cada tema, como `state/tasks.blood` |
| un servidor, un archivo o trabajo en otro hilo | `services/`, como `services/connection.blood` |
| imágenes | `assets/` |
| fuentes | `fonts/` |

La prueba de una función se queda junto a esa función. En `tests/` solo van las pruebas que necesitan la ventana.

Todos los archivos Blood de una app empiezan con el mismo `namespace`, así que cada uno puede usar lo que hay en los demás sin importarlo. También puedes mover un archivo a otra carpeta sin cambiar nada en él. `oxy` encuentra las pruebas y los archivos de estilo en cualquier carpeta.

El [chat](showcase.md) también tiene estas carpetas, así que puedes verlas en una app más grande.

> [!NOTE]
> `oxy` solo reconoce los nombres `src-oxy/` y `src-webview/`. Los demás son una sugerencia, y una app con todos sus archivos Blood en una sola carpeta funciona como antes.
