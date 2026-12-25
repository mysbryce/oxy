# Data table

Una [tabla](table.md) con títulos que la ordenan.

![Tres archivos, ordenados por nombre](pictures/data-table.png)

[code]

La tabla no ordena nada por sí misma. `onChange` recibe la `key` del título en el que se hace clic, como `name`, o `-name` cuando el mayor va primero, y entonces la app ordena sus filas. Eso funciona también cuando las filas vienen de una base de datos y aquí solo hay unas pocas.

## Filas que se pueden elegir

`checked` marca una fila. Una [casilla](checkbox.md) sin palabras en la primera columna permite elegir varias:

![Una tabla con una casilla en cada fila](pictures/data-table-choose.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `columns` | un `title` por cada una, y además `key`, `width` y `textAlign`. Solo se puede ordenar por una columna con `key` |
| `rows` | un `o.tr` por cada una, con un `o.td` por cada columna |
| `value` | la `key` del orden actual, con un `-` delante para el sentido inverso |
| `onChange` | recibe el siguiente orden |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-data-table` | la tabla |
| `.oxy-sort` | un título que ordena, también con `:checked` |
| `tr:checked` | una fila elegida |
