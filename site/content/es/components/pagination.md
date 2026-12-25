# Pagination

Los números de las páginas de una lista larga.

![La página cuatro de doce](pictures/pagination.png)

[code]

El primer argumento es la página abierta, que empieza en 1, y el segundo es cuántas hay. `onChange` recibe la siguiente como texto:

[code]

Cuando hay muchas páginas, solo se muestran la primera, la última y las que están junto a la abierta.

## Debajo de una tabla

![Una tabla pequeña con las páginas debajo](pictures/pagination-table.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `page` | el número de la página abierta |
| `count` | cuántas páginas hay |
| `onChange` | recibe el número de la siguiente, como texto |

## Su aspecto

[code]
