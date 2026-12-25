# Select

Una lista que se despliega, para elegir una entre muchas respuestas.

![Una lista abierta de tamaños](pictures/select.png)

[code]

`onChange` recibe el `value` de la opción. Una opción que no lo tiene da su texto.

## Nada elegido todavía

Mientras ninguna opción tiene el `value`, el select muestra su `placeholder`.

![Un select que pide un país](pictures/select-placeholder.png)

[code]

## Grupos

Un `span` es el título de las opciones que tiene debajo, y un `hr` es una línea entre ellas.

![Una lista con dos títulos y una línea](pictures/select-group.png)

[code]

Para una lista larga, un [combobox](combobox.md) tiene un campo de búsqueda.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el `value` del `option` elegido |
| `onChange` | recibe el siguiente |
| `placeholder` | lo que muestra mientras no hay nada elegido |
| `disabled` | lo desactiva. En un `option`, es solo para ese |

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | abre la lista, y elige la opción |
| Up, Down, Home, End | recorren las opciones |
| Escape | cierra la lista |

## Su aspecto

| Parte | Qué es |
|---|---|
| `select` | el que está cerrado |
| `.oxy-menu` | la lista. Nunca es más estrecha que el select |
| `option:checked` | la opción elegida |
