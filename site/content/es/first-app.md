# Tu primera app

En unos minutos crearás un contador, lo cambiarás y lo probarás. Decide antes cómo será la ventana, porque de eso depende lo que crea `oxy create`.

| | Nativa | Webview |
|---|---|---|
| Escribes la ventana en | Blood | HTML, CSS y JavaScript |
| La dibuja | Oxy, en la tarjeta gráfica | el webview del sistema |
| Conviene para | herramientas pequeñas y rápidas | páginas que ya tienes o bibliotecas web |
| Funciona en | Windows | Windows y Linux |

## Créala

[code]

Pregunta el nombre y cómo se hace la ventana. Para una página web pregunta también el framework, el lenguaje y el gestor de paquetes. En un script, o cuando lo hace un agente de IA, dilo en el comando y no preguntará nada:

[code]

`oxy new` es el mismo comando. Estos son los archivos que más vas a cambiar. En [Carpetas de una app](structure.md) están todos.

| | Nativa | Webview |
|---|---|---|
| El estado y los mensajes | `state/state.blood` | `src-oxy/state/state.blood` |
| Lo que muestra la ventana | `view/view.blood` | `src-webview/index.html` |
| Su aspecto | `view/app.style` | `src-webview/style.css` |
| Las pruebas de la ventana | `tests/window_tests.blood` | `src-oxy/tests/window_tests.blood` |

## Ejecútala

[code]

`oxy dev` abre la app y termina cuando cierras la ventana. Déjalo abierto mientras trabajas, porque vigila tus archivos y muestra cada cambio:

| Cambias | Qué pasa |
|---|---|
| un archivo de estilo | la ventana abierta recibe el estilo nuevo |
| la página | la página se vuelve a cargar. Con una herramienta web como Vite, lo hace esa herramienta |
| código Blood | Oxy compila la app y la abre otra vez, con un estado nuevo |

En los dos primeros casos la app conserva su estado. Los errores aparecen en la terminal, y la ventana abierta se queda como está hasta que los corriges.

## Cámbiala

Toda app tiene un estado, mensajes y un `update` que cambia el estado. Añade un botón que reste uno. En `state/state.blood`, añade un mensaje e indica qué hace:

[code]

Después envía el mensaje desde la ventana. En una app nativa, añade una línea a `view/view.blood`:

[code]

En una app con webview, añade esto a `src-webview/index.html`:

[code]

## Pruébala

Una prueba abre la ventana real y la usa como lo haría una persona. Añade esto a `tests/window_tests.blood` y ejecuta `oxy test`. Este ejemplo es para una app nativa. En una app con webview, copia la prueba que ya existe y cambia sus pasos.

[code]

## Dásela a alguien

[code]

En la carpeta `release` están ahora la app, un instalador y una versión portátil. [Crea instaladores](installers.md) lo explica con más detalle.

Un agente de IA también puede trabajar en tu app: `AGENTS.md` le indica los comandos y los archivos.
