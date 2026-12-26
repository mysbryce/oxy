# Table

Filas y columnas. Para títulos que ordenan las filas, está la [tabla de datos](data-table.md).

![Una tabla con tres columnas](pictures/table.png)

[code]

Todas las columnas son igual de anchas.

## Anchuras, y más que texto

Un `width` en una celda es solo para esa celda, así que escríbelo en cada fila. Un `td` con un texto vacío puede tener un `child`.

![Una tabla con una columna estrecha y una etiqueta en cada fila](pictures/table-width.png)

[code]

## Una tabla larga

Una caja con un `height` y `overflow: "auto"` permite desplazarla. Con cientos de filas, añade `tr { height: 36px; content-visibility: auto }` a tu archivo de estilo, y Oxy dibujará solo las que están cerca de lo que muestra la ventana. Para muchos miles, una [paginación](pagination.md) es más rápida.

## Su aspecto

[code]
