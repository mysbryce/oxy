# Toggle group

Botones de los que siempre hay uno pulsado, como izquierda, centro y derecha.

![Izquierda, centro y derecha, y está elegido izquierda](pictures/toggle-group.png)

[code]

Basta un mensaje para todo el grupo. Recibe el `value` del botón que alguien pulsa, así que aquí `Side` es `Side(str)`.

## Con símbolos

![Tres símbolos, y está elegido el primero](pictures/toggle-group-symbol.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el `value` del botón pulsado |
| `onChange` | recibe el `value` del siguiente |
| `disabled` | desactiva el grupo entero. En un `toggle`, es solo para ese |

## Su aspecto

`.oxy-toggle-group` es la fila, y `.oxy-toggle` cada uno de sus botones:

[code]
