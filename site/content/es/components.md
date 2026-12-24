# Componentes

Las apps nativas tienen más de 50 componentes. Funcionan con el teclado y con un lector de pantalla, y se ven bien sin que escribas ningún estilo.

## Botones

![Botones, interruptores y un menú](pictures/actions.png)

[code]

Las variantes son `secondary`, `outline`, `ghost`, `danger` y `link`.

`button_group` une varios botones en una sola pieza. También puede llevar un texto, un campo o un menú, y `orientation: "vertical"` los pone uno debajo de otro. Con un `value`, muestra cuál es el botón elegido:

[code]

## Formularios

![Un formulario con un calendario y un control deslizante](pictures/forms.png)

[code]

`field` pone un nombre encima del control, y una ayuda o un error debajo. Con `orientation: "horizontal"`, el control queda a la derecha. Un control deslizante es un `input` con `type: "range"`.

[code]

`variant: "card"` pone un borde alrededor de una casilla, un interruptor o un botón de opción, y el texto que va después de las props es una segunda línea.

### Grupos

![Campos y botones en grupos](pictures/groups.png)

`input_group` es un solo borde alrededor de un campo y de lo que va con él. Escribe las partes en el orden en que se ven. Un `addon` es una parte con su propio fondo, para uno de los extremos:

[code]

`search`, `address`, `email` y `price` son inputs. Ahí también funcionan un `select` y un `menu`. Con `disabled: true` en el grupo se desactiva todo lo que contiene.

Un elemento con `onChange` recibe el `value` de lo que se pulse dentro de él. Por eso una lista, un grupo de botones de opción, unas pestañas o un menú necesitan un solo mensaje.

## Contenido

![Pestañas, y una tarjeta con una persona, etiquetas y una barra de progreso](pictures/content.png)

[code]

`data_table` es una `table` que se ordena al pulsar sus títulos. La app recibe `name`, o `-name` para el orden inverso, y ordena ella misma las filas:

[code]

Cada fila de `rows` es un `o.tr` con un `o.td` por columna. `checked: true` la marca como elegida.

### Gráficos

![Barras de dos tipos de fruta, y los números de un mes](pictures/charts.png)

[code]

El `type` es `bar`, `line`, `area` o `pie`. `variant: "stacked"` pone las barras de un mismo mes una encima de otra. Un gráfico circular tiene un solo número en cada serie y no lleva etiquetas.

`percent` es una función de tu app que recibe un `f32` y devuelve un texto, como `62 %`. Sin ella se ven los números tal cual. Si falta un número, escribe `std.f32.NAN`.

Al poner el ratón sobre un mes, aparecen sus números. Un lector de pantalla los lee todos.

## Paneles

![Un menú de navegación abierto, dos partes con una línea entre ellas y un carrusel](pictures/panels.png)

[code]

La línea entre las dos partes de un `resizable` se mueve con el ratón. Para conservar el tamaño la próxima vez, recíbelo con `onChange` y guárdalo. Un `carousel` muestra un hijo cada vez, y `s.slide` empieza en 1.

Un `navigation_menu` tiene los sitios principales de una app. Mientras uno está abierto, el ratón y las flechas izquierda y derecha pasan al siguiente.

## Delante de la ventana

![Un diálogo delante de la ventana](pictures/windows.png)

[code]

Los menús y los popovers se abren y se cierran solos. Escape los cierra, y las flechas mueven la selección en un menú. Dentro de un menú, un `span` es el título de las líneas que tiene debajo, y un `hr` las separa. `title: "text"` en cualquier elemento es su tooltip.

- `dialog` puede contener cualquier cosa. `alert_dialog` es para una pregunta que necesita respuesta, así que no se cierra al hacer clic fuera.
- `drawer` entra deslizándose desde el lado que indica `side`: `left`, `right`, `top` o `bottom`. Su `size` es `small` o `large`, o bien dale un `width`.
- `menubar` es una fila de menús, para una ventana con su propia barra de título. Las demás ventanas tienen el menú del sistema, en [Usa el sistema](desktop.md).
- `context_menu` recibe las mismas dos cosas que `menu`, y se abre donde se hace clic en la primera con el botón derecho.
- `hover_card` también recibe dos cosas, y muestra la segunda mientras el ratón está sobre la primera.

El teclado no llega a un menú contextual ni a una hover card, así que lo que contienen debe estar también en otro sitio.

## Todos los componentes

| Para | Componentes |
|---|---|
| Botones | `button`, `button_group`, `toggle`, `toggle_group` |
| Formularios | `field`, `input`, `input_group`, `addon`, `checkbox`, `toggle_switch`, `radio_group`, `select`, `combobox`, `number_input`, `input_otp`, `calendar`, `date_picker` |
| Páginas | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details`, `navigation_menu`, `carousel`, `resizable`, `header`, `footer` |
| Contenido | `card`, `item`, `table`, `data_table`, `badge`, `avatar`, `avatar_group`, `chart`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `separator`, `kbd`, `code`, `a`, `i` |
| Delante de la ventana | `dialog`, `alert_dialog`, `drawer`, `menu`, `menubar`, `context_menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` muestra un símbolo, y `command` es un campo de búsqueda con una lista de acciones.

## Cambia su aspecto

Un componente está hecho con los mismos elementos que usas tú, y su aspecto es una lista de reglas en el archivo de estilo de Oxy. Las tuyas tienen prioridad, así que puedes cambiarlo todo.

Para un solo sitio, usa las props, o los mismos nombres a continuación. En un menú o un popover, se aplican al panel que se abre:

[code]

Para toda la app, escribe reglas en un archivo `.style`. Cada componente tiene una clase que empieza por `oxy-`, y sus partes también. Un `variant` o un `size` puede tener cualquier nombre:

[code]

| Parte | Dónde está |
|---|---|
| `.oxy-lines`, `.oxy-title` | las dos líneas de un `item`, un `alert`, un `toast` o una opción con ayuda, y la primera de ellas |
| `.oxy-choice` | la etiqueta de un `checkbox`, un `toggle_switch` o un `radio`, también con `:checked` |
| `.oxy-menu`, `.oxy-popover` | el panel de un menú o un select, y el de un popover |
| `.oxy-addon`, `.oxy-error` | el extremo de un `input_group`, y el error de un `field` |
| `.oxy-handle`, `.oxy-dot`, `.oxy-slide` | la línea de un `resizable`, y los puntos y el hijo visible de un `carousel` |
| `.oxy-sort` | un título de `data_table` que la ordena |
| `.oxy-navigation-panel` | lo que se abre debajo de un `navigation_item` |
| `.oxy-series-1` a `.oxy-series-8` | el `color` de cada serie de un `chart`, en su orden |

[component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) tiene todas las reglas, para leerlas o copiarlas.

## Símbolos

`o.i("star")` dibuja un símbolo, y `.child(o.i("star"))` lo pone dentro de un botón. Estos nombres funcionan:

[code]

En Linux, Blood los dibuja con caracteres normales, así que algunos son más sencillos. Ahí, `magnifyingglass` es un `?`.

`chevron.forward` y `chevron.backward` son nuestros. Señalan hacia donde va el texto y de donde viene, también en una ventana que va [de derecha a izquierda](style.md).

## Crea los tuyos

Un componente es una función que devuelve un elemento:

[code]

`blood map --sig 'oxy.native.*'` muestra todos los nuestros con lo que reciben, y en [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) hay un ejemplo de cada uno.

Todavía no hay un campo de texto de varias líneas. Antes tiene que admitirlo Blood ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).
