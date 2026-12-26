# Prueba tu app

Las pruebas forman parte de Blood y de Oxy, así que no tienes que instalar nada. `oxy test` ejecuta todas las pruebas de los archivos `*_tests.blood`.

## Prueba una función

`update` es una función normal. Una prueba la llama y mira el estado:

[code]

## Prueba la app completa

Una prueba de extremo a extremo abre la ventana real y la usa con clics y teclas de verdad:

[code]

Una app nativa usa `oxy.native.check` del mismo modo, con su `view` y su `STYLE`. Una app con `serve` usa `oxy.webview.check_serve`.

| Paso | Qué hace |
|---|---|
| `.Click("Add")` | hace clic en un control, también en una casilla |
| `.RightClick("notes.txt")` | hace clic con el botón derecho del ratón |
| `.Type("Name", "Ann")` | sustituye el texto de un campo, o elige en un `<select>` de una página |
| `.Type("Message", "Hi\n")` | hace lo mismo y después pulsa Enter |
| `.See("Saved")` | espera hasta que estas palabras estén en la ventana |
| `.Gone("Loading")` | espera hasta que desaparezcan |
| `.Window("settings")` | hace los pasos siguientes en otra ventana |

El nombre de un control es lo que dice un lector de pantalla: su texto, su etiqueta o su `aria-label`. Cada paso espera hasta cinco segundos, así que nunca hace falta escribir una pausa. Cuando uno falla, la prueba dice qué paso era y qué mostraba la ventana:

[code]

## Conviene saber

- `oxy test -k buttons` ejecuta solo las pruebas que tienen esa palabra en el nombre.
- Una prueba tiene sus propios datos, así que nunca cambia lo que guardó la app real.
- En una prueba nadie puede responder a un diálogo de archivos, así que devuelve `.None`, como si la persona hubiera cancelado.
- Las pruebas necesitan una pantalla. En un servidor Linux, usa `xvfb-run oxy test`.
- Una ventana nunca es mayor que la pantalla. Si un control no cabe, la prueba lo dice.
- Lo que `main` hace antes de `run`, como `oxy.on_maximize`, solo ocurre en una prueba si la prueba también lo hace.
- Blood detiene una prueba a los 30 segundos. `@timeout(ms: 120000)` en la línea anterior a un `test` largo le da más tiempo.
- `.See` lee tu página, y nunca el sitio web de un `oxy.webview.View`.
