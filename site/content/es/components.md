# Componentes

Las apps nativas tienen unos 40 componentes. Funcionan con el teclado y con un lector de pantalla, y se ven bien sin que escribas ningún estilo.

## Botones

![Botones, interruptores y un menú](pictures/actions.png)

[code]

Las variantes son `secondary`, `outline`, `ghost`, `danger` y `link`. `button_group` une varios botones.

## Formularios

![Un formulario con un calendario y un control deslizante](pictures/forms.png)

[code]

Un `input` puede ser un campo de texto, un `checkbox`, un interruptor (`role: "switch"`) o un control deslizante (`type: "range"`). `field` pone un nombre encima del control, y una ayuda o un error debajo.

Un elemento con `onChange` recibe el `value` de lo que se pulse dentro de él. Por eso una lista, un grupo de botones de opción, unas pestañas o un menú necesitan un solo mensaje.

## Contenido

![Pestañas, una tabla, mensajes y una tarjeta](pictures/content.png)

[code]

También están `sidebar`, `breadcrumb`, `pagination`, `accordion`, `avatar`, `empty`, `spinner`, `skeleton`, `hr` y `kbd`.

## Delante de la ventana

![Un diálogo delante de la ventana](pictures/windows.png)

[code]

Los menús y los popovers se abren y se cierran solos. Escape los cierra, y las flechas mueven la selección en un menú. `o.hover_card` recibe las mismas dos cosas que `o.popover`, y muestra la segunda mientras el ratón está sobre la primera. El teclado no llega a ella, así que lo que contiene debe estar también en otro sitio. `side: "right"` coloca un diálogo en ese lado. `title: "text"` en cualquier elemento es su tooltip.

## Todos los componentes

| Para | Componentes |
|---|---|
| Botones | `button`, `button_group`, `toggle`, `toggle_group` |
| Formularios | `field`, `input`, `input_group`, `select`, `combobox`, `radio_group`, `calendar`, `date_picker` |
| Páginas | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details` |
| Contenido | `card`, `item`, `table`, `badge`, `avatar`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `kbd`, `code`, `a`, `i` |
| Delante de la ventana | `dialog`, `menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` muestra un símbolo, y `command` es un campo de búsqueda con una lista de acciones.

## Cambia su aspecto

Cada componente tiene una clase que empieza por `oxy-`. Un archivo `.style` puede cambiarla y añadir tus propias variantes:

[code]

## Símbolos

`o.i("star")` dibuja un símbolo, y `.child(o.i("star"))` lo pone dentro de un botón. Estos nombres funcionan:

[code]

## Crea los tuyos

Un componente es una función que devuelve un elemento:

[code]

`blood map --sig 'oxy.native.*'` muestra todos los nuestros con lo que reciben, y en [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) hay un ejemplo de cada uno.

Todavía no hay un campo de texto de varias líneas ni un elemento para imágenes.
