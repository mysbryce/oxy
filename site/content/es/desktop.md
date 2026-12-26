# Usa el sistema

`oxy.desktop` ofrece lo que una página o una ventana no puede hacer por sí sola: archivos, notificaciones, menús, la bandeja y más. Los dos front ends usan las mismas funciones, y una app nueva puede llamarlas directamente desde `update`.

[code]

La mayoría puede fallar, así que indica qué pasa en ese caso, como hace `catch` aquí.

## Qué hay

| Para | Funciones |
|---|---|
| Pedir un archivo o una carpeta | `open_file`, `open_folder`, `save_file` |
| Guardar ajustes hasta la próxima vez | `save_settings`, `load_settings` |
| Guardar una contraseña o un token cifrados | `save_secret`, `load_secret`, `delete_secret` |
| Portapapeles | `write_clipboard`, `read_clipboard` |
| Abrir algo en otro programa, o mostrar dónde está un archivo | `open_link`, `open_path`, `reveal` |
| Un atajo que funciona en cualquier programa | `shortcut`, `remove_shortcut` |
| Menús y bandeja | `set_menu`, `show_menu`, `set_tray` |
| Progreso y un número en la barra de tareas | `set_progress`, `set_badge` |
| Arrancar al iniciar sesión | `start_with_computer`, `starts_with_computer` |
| Notificaciones y un archivo de registro | `notify`, `log` |
| Botones de tu propia barra de título | `minimize`, `toggle_maximize`, `is_maximized`, `close` |

`blood show oxy.desktop.open_file` explica una de ellas.

## Pide un archivo

[code]

La app espera hasta que la persona responde. `.None` significa que ha cancelado.

## Abre archivos con la app

La gente suelta un archivo en la ventana o hace doble clic en él. Llama a esto en `main`, antes de `run`, y `update` recibirá la ruta de cada archivo como un mensaje:

[code]

Para el doble clic, escribe en `oxy.json` las extensiones de tus archivos, por ejemplo `"files": ["note"]` para `list.note`. La app instalada es entonces uno de los programas que los abren, y nadie pierde el programa que había elegido antes. Si la app ya está abierta, recibe el archivo y no se abre otra.

Una página no puede enviar este mensaje por su cuenta, así que la ruta siempre es de un archivo que ha elegido una persona. En Windows, una página puede usar `preventDefault` para quedarse con un archivo que sueltan en ella. En Linux, siempre lo recibe la app.

## Menús

Un menú es una lista de líneas, y cada una envía un mensaje:

[code]

`show_menu` recibe las mismas líneas y las abre donde está el ratón. `set_tray(WINDOW, lines)` las pone en un icono de la bandeja. Cuando cambie una marca de verificación, vuelve a llamar a la función.

## Seguir en la bandeja

Con `close_to_tray: true` en `oxy.Window`, cerrar la ventana solo la oculta, y la app sigue en marcha:

[code]

Para esto, la app necesita un icono en la bandeja. Sin él, cerrar la ventana termina la app, porque nadie podría volver a abrirla. En Windows, un clic en el icono también muestra la ventana.

## Muestra el progreso en la barra de tareas

El botón de la app en la barra de tareas puede mostrar cuánto ha avanzado un trabajo, y así se ve mientras se usa otra app. También puede llevar un número pequeño, como la cantidad de mensajes nuevos:

[code]

`.Running` es para un trabajo que nadie sabe cuánto dura, y `.Failed` pone el botón en rojo. `0` quita el número. En Windows, el número se detiene en 99.

## Diferencias en Linux

- Los atajos solo funcionan con X11, porque Wayland no los permite.
- Los secretos necesitan un llavero, como GNOME Keyring o KWallet. Sin él, `save_secret` falla y no guarda nada.
- GNOME solo muestra iconos en la bandeja con su extensión AppIndicator. Ubuntu ya la incluye.
- Una app nativa no recibe los archivos que se sueltan en su ventana, y cada doble clic abre otra ventana.
- Una app nativa termina al cerrar su ventana, también con `close_to_tray`.
- `reveal` selecciona el archivo solo si el gestor de archivos sabe hacerlo, como los de GNOME y KDE. Si no, abre la carpeta.
- El progreso y el número solo aparecen en un dock que los conozca, como los de Ubuntu y KDE, y solo si la app se instaló desde su `.deb`.
