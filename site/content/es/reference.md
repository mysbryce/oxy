# Referencia

## El comando oxy

| Comando | Qué hace |
|---|---|
| `oxy create` | pregunta qué quieres hacer y crea una app nueva. `oxy new` es el mismo comando |
| `oxy create NAME --native` | crea una app nativa en la carpeta `NAME`, sin preguntas |
| `oxy create NAME --webview` | crea una app que muestra una página web |
| `oxy create NAME --vite TEMPLATE` | crea una página web con Vite, por ejemplo `react-ts` |
| `oxy init` | añade Oxy al [proyecto web](web-tools.md#add-oxy-to-a-page-that-you-have) de esta carpeta |
| `oxy dev` | ejecuta la app hasta que se cierra su ventana, y muestra cada cambio en sus archivos |
| `oxy test` | ejecuta las pruebas, y `oxy test -k NAME` solo algunas |
| `oxy build` | genera la versión final y sus instaladores |
| `oxy build KIND` | genera solo uno: `setup`, `msi`, `deb`, `portable` o `folder` |
| `oxy installer` | pone la ventana del instalador en la app, para cambiarla |
| `oxy key` | crea la clave que firma las versiones nuevas |
| `oxy doctor` | busca todo lo que Oxy necesita en este equipo y dice cómo conseguir lo que falta |
| `oxy --version` | dice qué versión es y si hay una más nueva. `oxy create` también lo avisa |

## oxy.json

Las rutas parten de la carpeta de este archivo.

| Nombre | Qué es |
|---|---|
| `title` | el nombre que ve la gente |
| `publisher` | quién la ha hecho |
| `description` | qué hace, en una línea |
| `links` | el comienzo de los enlaces que abren la app, como `my-app` |
| `files` | las extensiones de los archivos que se abren con la app, como `["note"]` |
| `updates` | la dirección de las versiones nuevas, que da `oxy key` |
| `key` | la parte pública de tu clave, que da `oxy key` |
| `page` | la carpeta con la página terminada |
| `dev` | el comando que inicia el servidor de la herramienta web |
| `devUrl` | la dirección de ese servidor |
| `build` | el comando que genera la página terminada |
| `types` | el archivo para los tipos de TypeScript, que termina en `.d.ts` |

Los cinco últimos son solo para apps con webview.

## oxy.Window

| Campo | Si falta | Qué es |
|---|---|---|
| `id` | obligatorio | da nombre a la carpeta de datos de la app. Usa el mismo nombre que en `package.blood` |
| `title` | obligatorio | el texto de la barra de título |
| `width`, `height` | 800, 600 | el tamaño la primera vez que se abre, en puntos |
| `min_width`, `min_height` | 0, 0 | el tamaño más pequeño que se le puede dar a la ventana |
| `resizable` | `true` | `false` deja la ventana en `width` y `height`. Por ahora, una app nativa en Linux no lo tiene en cuenta |
| `always_on_top` | `false` | `true` mantiene la ventana delante de todas las demás, solo en Windows |
| `title_bar` | `true` | `false` oculta la barra de título del sistema |
| `transparent` | `false` | deja ver lo que hay detrás de la ventana |
| `color_scheme` | `.System` | `.Light` o `.Dark` si la ventana no debe seguir [al sistema](style.md#light-and-dark) |
| `one_window` | `true` | `false` abre otra ventana cuando se abre la app de nuevo |
| `close_to_tray` | `false` | `true` mantiene la app [en la bandeja](desktop.md#stay-in-the-tray) cuando se cierra su ventana |
| `websites` | ninguno | los sitios web a los que puede acceder una página |
| `own_scripts_only` | `false` | con `true`, la página solo ejecuta los [scripts que son archivos de la app](safety.md#only-your-own-scripts) |
| `zoom` | 1 | el tamaño de [todo lo que hay en la ventana](windows.md#make-everything-larger) |

## Pasa a un Oxy más nuevo

Una app conserva su versión de Oxy hasta que la cambias. Descarga el nuevo comando `oxy` como en [Instala Oxy](install.md) y escribe su versión en cada `tag` de Oxy en `package.blood`, por ejemplo `tag: "v0.7.15"`. Después ejecuta esto en la carpeta de ese archivo:

[code]

El [changelog](https://github.com/mysbryce/oxy/blob/main/CHANGELOG.md), en inglés, dice qué hay de nuevo y qué tienes que cambiar en tu app.

## Busca algo

Blood conoce todas las funciones de la versión que usa tu app:

[code]

Todo este sitio web en un archivo, para un agente de IA y en inglés: [llms-full.txt](../llms-full.txt).
