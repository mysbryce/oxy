# Accordion

Títulos que muestran su texto al hacer clic en ellos. Solo uno está abierto a la vez.

![Tres preguntas, y la primera está abierta](pictures/accordion.png)

[code]

El primer argumento es un nombre. Cada acordeón de una ventana necesita el suyo. La ventana recuerda qué está abierto, así que la app no necesita ningún mensaje para eso.

## Cada uno por su cuenta

Sin un acordeón, un `details` se abre y se cierra solo, y los demás se quedan como están.

![Dos títulos que están abiertos a la vez](pictures/accordion-details.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `name` | el primer argumento de un `accordion` |
| `open` | si un `details` está abierto al principio |

El primer hijo de un `details` es su `summary`, y después puede ir cualquier elemento.

## Teclado

| Tecla | Qué hace |
|---|---|
| Tab | pasa al siguiente título |
| Space, Enter | lo abre o lo cierra |

## Su aspecto

[code]
