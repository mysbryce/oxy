# Carousel

Muestra un hijo cada vez, con flechas y un punto por cada uno.

![La primera de tres tarjetas, con puntos debajo](pictures/carousel.png)

[code]

El primer argumento es el número del hijo que se muestra, que empieza en 1. `onChange` recibe el siguiente como texto, como en una [paginación](pagination.md).

## Avance automático

Para que avance por sí mismo cada pocos segundos, `update` necesita un mensaje que se envíe a sí mismo otra vez con `oxy.send_after`:

[code]

El 3 es el número de hijos. El primer `Next` sale de otro lugar de `update`, por ejemplo del mensaje que abre la página. No lo inicies dos veces, porque cada uno sigue para siempre.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `page` | el número del hijo que se muestra |
| `children` | lo que recorre |
| `onChange` | recibe el número del siguiente, como texto |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-carousel` | todo |
| `.oxy-slide` | el hijo que se muestra |
| `.oxy-carousel-bar` | las flechas y los puntos |
| `.oxy-dot` | un punto, también con `:checked` |
