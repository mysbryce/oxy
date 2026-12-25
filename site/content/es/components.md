# Componentes

Las apps nativas tienen más de 50 componentes, desde un botón hasta un gráfico. Funcionan con el teclado y con un lector de pantalla, y se ven bien sin que escribas ningún estilo.

Cada uno tiene una página con imágenes, ejemplos y lo que recibe. Un componente es una función de `o`, y va en cualquier sitio donde vaya un elemento:

[code]

Un elemento con `onChange` recibe el `value` de lo que se pulse dentro de él. Por eso una lista, un grupo de botones de opción, unas pestañas o un menú necesitan un solo mensaje.

## Botones

- [Button](components/button.md)
- [Button group](components/button-group.md)
- [Toggle](components/toggle.md)
- [Toggle group](components/toggle-group.md)

## Formularios

- [Form](components/form.md)
- [Field](components/field.md)
- [Input](components/input.md)
- [Input group](components/input-group.md)
- [Number input](components/number-input.md)
- [Input OTP](components/input-otp.md)
- [Checkbox](components/checkbox.md)
- [Switch](components/switch.md)
- [Radio group](components/radio-group.md)
- [Select](components/select.md)
- [Combobox](components/combobox.md)
- [Slider](components/slider.md)
- [Calendar](components/calendar.md)
- [Date picker](components/date-picker.md)

Todavía no hay un campo de texto de varias líneas. Antes tiene que admitirlo Blood ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).

## Páginas

- [Tabs](components/tabs.md)
- [Sidebar](components/sidebar.md)
- [Breadcrumb](components/breadcrumb.md)
- [Pagination](components/pagination.md)
- [Navigation menu](components/navigation-menu.md)
- [Accordion](components/accordion.md)
- [Carousel](components/carousel.md)
- [Resizable](components/resizable.md)

## Contenido

- [Card](components/card.md)
- [Item](components/item.md)
- [Log](components/log.md)
- [Table](components/table.md)
- [Data table](components/data-table.md)
- [Badge](components/badge.md)
- [Avatar](components/avatar.md)
- [Chart](components/chart.md)
- [Image](components/image.md)
- [Alert](components/alert.md)
- [Empty](components/empty.md)
- [Progress](components/progress.md)
- [Spinner](components/spinner.md)
- [Skeleton](components/skeleton.md)
- [Separator](components/separator.md)
- [Kbd](components/kbd.md)
- [Link](components/link.md)
- [Symbol](components/symbol.md)

## Delante de la ventana

- [Dialog](components/dialog.md)
- [Alert dialog](components/alert-dialog.md)
- [Drawer](components/drawer.md)
- [Menu](components/menu.md)
- [Context menu](components/context-menu.md)
- [Menubar](components/menubar.md)
- [Popover](components/popover.md)
- [Hover card](components/hover-card.md)
- [Tooltip](components/tooltip.md)
- [Toast](components/toast.md)
- [Command](components/command.md)

## Cambia su aspecto

Un componente está hecho con los mismos elementos que usas tú, y su aspecto es una lista de reglas en el archivo de estilo de Oxy. Las tuyas tienen prioridad, así que puedes cambiarlo todo.

Para un solo sitio, usa las props, o los mismos nombres a continuación. En un menú o un popover, se aplican al panel que se abre:

[code]

Para toda la app, escribe reglas en un archivo `.style`. Cada componente tiene una clase que empieza por `oxy-`, y su página dice cuál. Un `variant` o un `size` puede tener cualquier nombre:

[code]

En [Estilo](style.md) está todo lo que puede decir una regla, y [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) tiene todas las nuestras, para leerlas o copiarlas.

## Crea los tuyos

Un componente es una función que devuelve un elemento:

[code]

`blood map --sig 'oxy.native.*'` muestra todos los nuestros con lo que reciben, y en [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) hay un ejemplo de cada uno.
