# Command

Un campo de búsqueda encima de una lista con todo lo que una app sabe hacer.

![Un campo de búsqueda con tres líneas debajo](pictures/command.png)

[code]

Oxy omite las líneas que no contienen el texto buscado. `onChange` recibe el `value` de la línea que alguien elige.

## Delante de la ventana

La mayoría de las apps lo abren con un atajo como Ctrl+K, dentro de un [diálogo](dialog.md):

![La misma lista en un diálogo](pictures/command-dialog.png)

[code]

El atajo viene de las [funciones de escritorio](../desktop.md). Para elegir un valor de una lista larga en un formulario, usa un [combobox](combobox.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `query` | el texto de la búsqueda |
| `options` | todo lo que se puede encontrar |
| `onQuery` | el mensaje para la búsqueda |
| `placeholder` | lo que dice la búsqueda vacía: `Search` |
| `none` | lo que dice cuando no coincide nada: `Nothing found` |
| `onChange` | recibe el `value` de la línea elegida |

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | pasa de la búsqueda a las líneas |
| Enter, Space | elige una línea |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-command` | la búsqueda con la lista |
| `.oxy-options` | la lista |
