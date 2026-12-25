# Drawer

Un panel que entra deslizándose desde un borde de la ventana, para cosas que necesitan más espacio que un [diálogo](dialog.md).

![Un panel en el borde derecho de la ventana](pictures/drawer.png)

[code]

La parte con `flexGrow` y `overflow` ocupa el espacio entre el título y los botones, y se puede desplazar.

## Desde otro lado

![Un panel en el borde inferior de la ventana](pictures/drawer-bottom.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `open` | si se muestra |
| `side` | `left`, `right`, `top` o `bottom`. Si no lo escribes, es `right` |
| `size` | `small` o `large`, para los lados `left` y `right`. O bien dale un `width` |
| `onClose` | el mensaje para la tecla Escape y para un clic fuera |
| `ariaLabel` | su nombre para un lector de pantalla |

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | recorre los controles que contiene |
| Escape | envía `onClose` |

## Su aspecto

[code]
