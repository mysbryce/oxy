# Checkbox

Algo a lo que se dice sí o no. También funciona un clic en sus palabras.

![Una casilla marcada, y una sin marcar](pictures/checkbox.png)

[code]

## Con ayuda

El último argumento es una segunda línea, y `variant: "card"` pone un borde alrededor de las dos.

![Dos casillas con una segunda línea, y una de ellas con borde](pictures/checkbox-card.png)

[code]

## Desactivado

![Una casilla que no se puede cambiar](pictures/checkbox-off.png)

[code]

## Sin palabras

En una tabla, la fila ya dice de qué se trata. Un `input` es la casilla sola, y necesita un `ariaLabel`:

![Solo la casilla](pictures/checkbox-alone.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `text` | las palabras de al lado, y el primer argumento |
| `checked` | si está marcada |
| `onClick` | el mensaje de cada clic. En `update`, invierte el valor |
| `variant` | `card` le pone un borde alrededor |
| `help` | una segunda línea, y el último argumento |
| `disabled` | la desactiva |

## Teclado

| Tecla | Qué hace |
|---|---|
| Space, Enter | la marca o la desmarca |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-choice` | la casilla con sus palabras, también con `:checked` |
| `input[type=checkbox]` | la casilla, también con `:checked` |
