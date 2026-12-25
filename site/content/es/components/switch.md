# Switch

Un ajuste que está activado o desactivado, y que tiene efecto al instante.

![Un interruptor activado, y uno desactivado](pictures/switch.png)

[code]

La función se llama `toggle_switch`. Cuando primero haya que pulsar Save, usa una [casilla](checkbox.md).

## Con ayuda

![Un interruptor con una segunda línea, dentro de un borde](pictures/switch-card.png)

[code]

## A la derecha

En una lista de ajustes, el interruptor suele estar al final de la línea. Un [field](field.md) hace eso:

![Un ajuste con su interruptor a la derecha](pictures/switch-field.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `text` | las palabras de al lado, y el primer argumento |
| `checked` | si está activado |
| `onClick` | el mensaje de cada clic |
| `variant` | `card` le pone un borde alrededor |
| `help` | una segunda línea, y el último argumento |
| `disabled` | lo desactiva |

## Teclado

| Tecla | Qué hace |
|---|---|
| Space, Enter | lo activa o lo desactiva |

## Su aspecto

[code]
