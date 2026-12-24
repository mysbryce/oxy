# Decide qué puede hacer una página

Una página no puede hacer nada que tu código Blood no indique. Las listas forman parte del programa, así que nada de la página puede cambiarlas.

## Funciones y mensajes

Con `run`, la página solo puede enviar los mensajes de tu enum. Con `serve`, solo llega a los nombres de tu `match`. Y solo puede hacerlo la página de la propia app. Los marcos de otros sitios web no reciben el objeto `oxy`, y sus mensajes se rechazan.

## Sitios web

La página solo carga datos, los envía y navega a los sitios de la lista y a sus propios archivos. Sin una lista, no llega a ningún otro equipo:

[code]

Un WebSocket necesita su propia línea, por ejemplo `wss://live.example.com`. WebRTC está siempre desactivado.

> [!WARNING]
> Cuando pones un sitio en la lista, en Windows quedan abiertos dos pequeños huecos, porque Chromium no tiene una regla para ellos. Un script de la página puede cargar por adelantado una dirección de cualquier sitio, y un worker creado con los archivos de la app no tiene límites. No pongas en la página código en el que no confíes.

## Archivos

Cuando una página envíe el nombre de un archivo, pide su ruta a `oxy.files`. El nombre nunca puede salir de la carpeta, ni con `..`, ni con una ruta completa, un enlace o un nombre especial de Windows. Necesita un `Dep` de `oxy.files` con `caps: [.Fs]` en `package.blood`:

[code]

## Secretos

La página recibe el estado completo. Nunca pongas en él una contraseña o un token. Guárdalo con `oxy.desktop.save_secret` y cárgalo en `update`, donde la app lo use.

## Avísanos de un problema

Si encuentras un problema de seguridad, comunícalo en privado como indica [SECURITY.md](https://github.com/mysbryce/oxy/blob/main/SECURITY.md).
