# Dialog

Una ventana pequeña delante de la de la app, para algo que hay que hacer primero.

![Un diálogo con un campo y dos botones](pictures/dialog.png)

[code]

Puede estar en cualquier parte del árbol, porque siempre se muestra en el centro de la ventana. La app lo abre activando `open`. `onClose` es para la tecla Escape y para un clic fuera del diálogo, así que `Cancel` tiene que volver a desactivar `open`:

[code]

Cuando se abre, su primer control recibe el teclado. Los controles de detrás no reciben nada hasta que se cierra.

| Para | Usa |
|---|---|
| una pregunta de sí o no | un [diálogo de alerta](alert-dialog.md) |
| algo largo, como los ajustes | un [drawer](drawer.md) |
| un archivo o una carpeta | los diálogos del propio sistema, de las [funciones de escritorio](../desktop.md) |

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `open` | si se muestra |
| `onClose` | el mensaje para la tecla Escape y para un clic fuera. Sin él, solo tus botones cierran el diálogo |
| `ariaLabel` | su nombre para un lector de pantalla |
| `width` | 420 si no lo escribes |

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | recorre los controles que contiene |
| Escape | envía `onClose` |

## Su aspecto

[code]
