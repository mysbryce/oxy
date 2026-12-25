# Avatar

Una persona: las primeras letras de su nombre, o una imagen, dentro de un círculo.

![Tres tamaños con letras, y uno con una imagen](pictures/avatar.png)

[code]

Con una imagen, un lector de pantalla dice las letras, o el `alt` cuando lo hay.

## Varias personas

`avatar_group` los pone unos encima de otros. El último puede ser un número.

![Cuatro círculos superpuestos](pictures/avatar-group.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `letters` | el primer argumento |
| `src` | una imagen de la carpeta de la app, como en una [imagen](image.md) |
| `size` | `small` o `large` |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-avatar` | el círculo. Para un cuadrado, define su `border-radius` |
| `.oxy-avatar-group` | la fila |
| `.oxy-avatar-place` | el espacio de cada uno en la fila, que es más estrecho que el círculo |
