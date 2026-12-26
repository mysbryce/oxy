# Resizable

Dos partes con una línea entre ellas que se puede mover.

![Una lista y una página con una línea entre ellas](pictures/resizable.png)

[code]

La primera parte empieza con su propio `width`. Su `minWidth` y su `maxWidth` se respetan mientras se mueve la línea, y también el `minWidth` de la segunda.

## Una debajo de otra

![Una página encima de una línea, y los mensajes debajo](pictures/resizable-vertical.png)

[code]

## Conserva el tamaño

La ventana recuerda el tamaño hasta que se cierra. Para el próximo arranque, `onChange` lo recibe en puntos, como texto, cuando se suelta el ratón. Guárdalo con los [ajustes](../desktop.md), y devuélvelo como `width`.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `first`, `second` | las dos partes |
| `orientation` | `vertical` las pone una debajo de otra. El tamaño es entonces un `height` |
| `onChange` | recibe el nuevo tamaño de la primera parte, como texto |
| `ariaLabel` | el nombre de la línea para un lector de pantalla |

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | va a la línea |
| Teclas de flecha | la mueven 16 puntos |

## Su aspecto

[code]
