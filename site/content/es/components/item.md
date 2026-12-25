# Item

Una cosa de una lista, o un ajuste: dos líneas de texto y, al final, lo que va con él.

![Dos ajustes con una etiqueta y un botón al final](pictures/item.png)

[code]

## Una lista de ellos

![Dos personas con sus letras al final](pictures/item-list.png)

[code]

Cuando la lista puede cambiar, da a cada elemento una `key`, como en React, para que la ventana sepa cuál es cuál.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `title` | la primera línea |
| `text` | la segunda línea, o `""` |
| `children` | lo que va al final |
| `onClick` | convierte el elemento entero en un botón para el ratón |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-item` | la caja |
| `.oxy-item > .oxy-lines` | las dos líneas |
| `.oxy-title` | la primera de ellas |
