# Combobox

Un [select](select.md) con un campo de búsqueda, para una lista larga.

![Una lista abierta con un campo de búsqueda encima](pictures/combobox.png)

[code]

La app guarda dos textos: `s.font` es la opción elegida, y `s.query` lo que alguien escribe en la búsqueda. Oxy omite las opciones que no contienen ese texto. Vacía la búsqueda cuando se elija algo, para que la lista vuelva a estar entera la próxima vez:

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `value` | el `value` de la opción elegida, o `""` |
| `query` | el texto de la búsqueda |
| `options` | la lista entera, un `option` por cada una |
| `onQuery` | el mensaje para la búsqueda |
| `placeholder` | lo que muestra mientras no hay nada elegido: `Choose` |
| `none` | lo que dice cuando no coincide nada: `Nothing found` |
| `onChange` | recibe el `value` de la siguiente opción |

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | lo abre, y la búsqueda recibe el teclado |
| Tab | pasa de la búsqueda a las opciones |
| Escape | lo cierra |

## Su aspecto

| Parte | Qué es |
|---|---|
| `button[variant=outline]` | el que está cerrado |
| `.oxy-popover` | el panel |
| `.oxy-command`, `.oxy-options` | la búsqueda con la lista, y la lista |
