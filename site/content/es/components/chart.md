# Chart

Números en forma de barras, líneas, áreas o un gráfico circular.

![Barras de dos tipos de visitantes, y los números de un mes](pictures/chart.png)

[code]

El primer argumento tiene una etiqueta por cada grupo de números, y cada `series` tiene un nombre y sus números. El ratón muestra los números de la etiqueta que tiene debajo, y un lector de pantalla los lee todos.

## Apiladas

![Los mismos números unos encima de otros](pictures/chart-stacked.png)

[code]

## Líneas y áreas

![Un gráfico con dos líneas](pictures/chart-line.png)

[code]

![El mismo gráfico con áreas rellenas](pictures/chart-area.png)

[code]

## Circular y de anillo

Cada porción es una serie con un solo número, así que no hay etiquetas.

![Un anillo con tres partes](pictures/chart-donut.png)

[code]

El último argumento es una función de tu app que escribe los números. Sin ella, se ven tal cual:

[code]

## Un número que falta

Escribe `std.f32.NAN` en su lugar. Entonces la barra se omite, y la línea tiene un hueco.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `labels` | el texto de cada grupo de números. Un gráfico circular no tiene |
| `series` | un `o.series` por cada color: un nombre, sus números, y un `color` cuando quieras otro |
| `type` | `bar`, `line`, `area` o `pie`. Si no lo escribes, es `bar` |
| `variant` | `stacked` para las barras, y `donut` para un gráfico circular |
| `format` | una función que escribe los números |
| `ariaLabel` | de qué trata el gráfico |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-chart` | todo. `height` es 240, `color` es para las palabras, y `border-color` para las líneas de fondo |
| `.oxy-series-1` a `.oxy-series-8` | el `color` de cada serie, en su orden |
| `.oxy-chart-part:hover` | la parte del gráfico que está bajo el ratón |
