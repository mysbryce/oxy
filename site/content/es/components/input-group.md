# Input group

Un solo borde alrededor de un campo y de lo que va con él, como un símbolo, una unidad o un botón.

![Un campo de búsqueda con un símbolo, y una dirección con su principio](pictures/input-group.png)

[code]

Escribe las partes en el orden en que se ven. Un `addon` tiene su propio fondo, y es para uno de los dos extremos.

## Con un botón o un menú

![Un campo con un botón al final, y uno con un menú](pictures/input-group-button.png)

[code]

## Tamaños

![Un grupo pequeño, uno normal y uno grande](pictures/input-group-size.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `size` | `small` o `large` |
| `variant` | `danger` dibuja un borde rojo. Lo pone un [field](field.md) con un error |
| `disabled` | desactiva todo lo que contiene |

Puede contener un [input](input.md), un [select](select.md), un [botón](button.md), un [menú](menu.md), un `span`, una [tecla](kbd.md), un [símbolo](symbol.md) y un `addon`.

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-input-group` | el borde y lo que tiene dentro |
| `.oxy-addon` | un extremo con su propio fondo |
| `.oxy-input-group > button` | un botón que tiene dentro |
