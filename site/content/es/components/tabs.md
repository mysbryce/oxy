# Tabs

Una fila de nombres, de los que uno está abierto. La app muestra debajo lo que le corresponde.

![Tres pestañas, y el texto de la primera](pictures/tabs.png)

[code]

Una pestaña recibe su `value` y sus palabras. Las pestañas no saben qué abren, así que el `match` puede estar en cualquier parte de la ventana.

## Tan anchas como la ventana

![Pestañas que se reparten toda la anchura](pictures/tabs-wide.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el `value` de la pestaña abierta |
| `onChange` | recibe el `value` de la siguiente |

Para las páginas de una app entera, usa una [barra lateral](sidebar.md) o un [menú de navegación](navigation-menu.md).

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | pasa al siguiente nombre |
| Space, Enter | lo abre |

## Su aspecto

[code]
