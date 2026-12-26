# Decide qué puede hacer una página

Una página no puede hacer nada que tu código Blood no indique. Las listas forman parte del programa, así que nada de la página puede cambiarlas.

## Funciones y mensajes

Con `run`, la página solo puede enviar los mensajes de tu enum. Con `serve`, solo tiene acceso a los nombres de tu `match`. Y solo puede hacerlo la página de la propia app. Los marcos de otros sitios web no reciben el objeto `oxy`, y sus mensajes se rechazan.

## Sitios web

La página solo puede cargar contenido de los sitios de la lista y de sus propios archivos, enviarles datos y navegar a ellos. Sin una lista, no puede acceder a ningún otro equipo:

[code]

Un WebSocket necesita su propia línea, por ejemplo `wss://live.example.com`. WebRTC está siempre desactivado.

> [!WARNING]
> Cuando pones un sitio en la lista, en Windows quedan abiertos dos pequeños huecos, porque Chromium no tiene una regla para ellos. Un script de la página puede cargar por adelantado una dirección de cualquier sitio, y un worker creado con los archivos de la app no tiene límites. No pongas en la página código en el que no confíes.

## Solo tus propios scripts

Con `own_scripts_only: true` en `oxy.Window`, la página solo ejecuta los scripts que son archivos de la app. Un script dentro del HTML, un `onclick` en una etiqueta y `eval` no hacen nada. Así, si alguien consigue meter su HTML en la página, ningún script de ahí se ejecuta. WebAssembly sigue funcionando. Antes de activarlo, pasa a un archivo tu propio código de este tipo, incluido el script de la página de una app nueva sin herramienta web.

También vale para los marcos de la página, y un sitio web de la lista tampoco puede añadir un script. Mientras una herramienta web sirve la página con `oxy dev`, valen las reglas de siempre, porque su recarga necesita un script propio. Por eso, prueba la app que hizo `oxy build` antes de publicarla.

## Archivos

Cuando una página envíe el nombre de un archivo, pide su ruta a `oxy.files`. El nombre nunca puede salir de la carpeta, ni con `..`, ni con una ruta completa, un enlace o un nombre especial de Windows. Necesita un `Dep` de `oxy.files` con `caps: [.Fs]` en `package.blood`:

[code]

## Secretos

La página recibe el estado completo. Nunca pongas en él una contraseña o un token. Guárdalo con `oxy.desktop.save_secret` y cárgalo en `update`, donde la app lo use.

## Avísanos de un problema

Si encuentras un problema de seguridad, comunícalo en privado como indica [SECURITY.md](https://github.com/mysbryce/oxy/blob/main/SECURITY.md).
