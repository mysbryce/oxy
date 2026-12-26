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
| Otros | `details`, `summary`, `dialog`, `popover`, `progress`, `img`, `i` para símbolos y `canvas` |

En [Componentes](components.md) está todo lo que se construye con ellos.

## Eventos

Un evento envía un mensaje. Para recibir lo que una persona escribe o elige, da el nombre de un mensaje que acepte texto:

[code]

`view` solo lee el estado, así que el texto que pasa a un elemento necesita `.clone()`.

## Listas

Crea los hijos en un bucle. Da a cada uno una `key`, para que Oxy sepa cuál es cuál cuando cambie la lista:

[code]

Una lista de cientos de filas se vuelve lenta si Oxy las dibuja todas. Da a las filas un `height` y `content-visibility: auto`, y Oxy dibujará solo las que están cerca de lo que muestra la ventana:

[code]

Con 1000 filas, cada dibujo tarda 9 ms en lugar de 20. `view` sigue creando todas las filas, así que mantenla sencilla. En una prueba están todas las filas, y `.Click` encuentra también la última.

## Tu propio dibujo

[code]

`o.canvas(draw, .{ width: 200.0, height: 80.0 }, [])` lo muestra, y los elementos de su lista quedan por delante.

## Imágenes

Pon los archivos en una carpeta `assets` de tu app y escribe su ruta en `src`:

[code]

Funcionan PNG y JPEG, de hasta 8192 píxeles por lado. Si solo escribes `width` o solo `height`, la imagen conserva su proporción. Sin ninguno de los dos, tiene el tamaño del archivo. `alt` dice lo que muestra la imagen: un botón que solo tiene una imagen toma de ahí su nombre, y es lo que se lee cuando falta el archivo. `oxy build` copia `assets` junto al programa.

## Lectores de pantalla

El nombre de un control es su texto o su `label`. Un botón que solo tiene un símbolo necesita uno: `.ariaLabel("Remove Milk")`. Las pruebas buscan los controles por ese mismo nombre.
