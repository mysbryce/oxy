# Dibuja una ventana nativa

Una ventana nativa es un árbol de elementos. `view` crea el árbol completo a partir del estado y Oxy lo dibuja en la tarjeta gráfica, sin un navegador de por medio.

[code]

## Elementos y props

Los elementos se llaman como en HTML y las props como en React. Primero va el texto, luego las props y al final los hijos. Todas las props funcionan también como llamadas, así que estas dos líneas hacen lo mismo:

[code]

| Tipo | Elementos |
|---|---|
| Cajas | `div`, `ul`, `li`, `hr` |
| Texto | `h1`, `h2`, `h3`, `p`, `span`, `label`, `code`, `kbd`, `a` |
| Controles | `button`, `input`, `select`, `option` |
| Tablas | `table`, `tr`, `th`, `td` |
| Otros | `details`, `summary`, `dialog`, `popover`, `progress`, `i` para símbolos y `canvas` |

En [Componentes](components.md) está todo lo que se construye con ellos.

## Eventos

Un evento envía un mensaje. Para recibir lo que una persona escribe o elige, da el nombre de un mensaje que acepte texto:

[code]

`view` solo lee el estado, así que el texto que pasa a un elemento necesita `.clone()`.

## Listas

Crea los hijos en un bucle. Da a cada uno una `key`, para que Oxy sepa cuál es cuál cuando cambie la lista:

[code]

## Tu propio dibujo

[code]

`o.canvas(draw, .{ width: 200.0, height: 80.0 }, [])` lo muestra, y los elementos de su lista quedan por delante.

## Lectores de pantalla

El nombre de un control es su texto o su `label`. Un botón que solo tiene un símbolo necesita uno: `.ariaLabel("Remove Milk")`. Las pruebas buscan los controles por ese mismo nombre.
