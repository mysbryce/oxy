# Button group

Une en una sola pieza botones que van juntos.

![Un botón de guardar con un menú al lado](pictures/button-group.png)

[code]

## Uno de varios

Con un `value`, el grupo muestra cuál es el botón elegido, y `onChange` recibe el siguiente. Sin líneas entre ellos, un [grupo de toggles](toggle-group.md) hace lo mismo.

![Año, mes y día en una sola pieza, y está elegido el mes](pictures/button-group-value.png)

[code]

## Con un campo

También puede llevar un texto, un [input](input.md), un [select](select.md) y un [menú](menu.md). Un grupo con un campo es tan ancho como el espacio que tiene.

![Un texto, un campo y un botón en una sola pieza](pictures/button-group-field.png)

[code]

## Uno debajo de otro

![Un más encima de un menos](pictures/button-group-vertical.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el `value` del botón elegido |
| `onChange` | recibe el `value` del siguiente |
| `orientation` | `vertical` pone los botones uno debajo de otro |
| `variant` | `outline` dibuja una línea alrededor del grupo y entre los botones. Si no lo escribes, el grupo toma la variante de su primer botón |
| `size` | `small` o `large`, para todo lo que contiene |
| `disabled` | desactiva todo lo que contiene |

## Su aspecto

[code]
