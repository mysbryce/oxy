# Toast

Un mensaje corto en la esquina de la ventana, que deja usar todo lo demás.

![Dos mensajes en la esquina de una ventana](pictures/toast.png)

[code]

`toasts` es la esquina, y no muestra nada mientras está vacía. Crea sus hijos a partir de una lista del estado, y da a cada uno una `key`.

## Haz que desaparezca

`oxy.send_after` envía un mensaje más tarde, y entonces `update` vuelve a quitar el toast del estado:

[code]

Es fácil que un toast pase desapercibido. Para algo que hay que leer sí o sí, usa una [alerta](alert.md), y cuando nadie esté mirando la ventana, una notificación de las [funciones de escritorio](../desktop.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `title` | la primera línea |
| `text` | la segunda, o `""` |
| `children` | lo que va al final, como un botón |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-toasts` | la esquina |
| `.oxy-toast` | un mensaje |
