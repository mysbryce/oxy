# Plugins

Un plugin es un paquete de Blood que añade funciones a tu app. No necesita conocer Oxy, así que cualquier paquete de Blood puede serlo.

## Añade uno

Indica los permisos que necesita, como `Env` para las variables de entorno. Blood rechaza un plugin que necesite más de lo que permites:

[code]

En una app con webview, ejecútalo en `src-oxy/`.

## Úsalo

Llámalo desde `update`, o escribe el nombre de cada función que puede usar una página con `serve`. La página no puede acceder a las demás:

[code]

La función que contiene esto dice lo que necesita el plugin, aquí `needs { std.sys.Env }`, y `main` lo proporciona con `std.sys.SystemEnv`. [examples/plugin](https://github.com/mysbryce/oxy/tree/main/examples/plugin) es una app completa.

## Antes de confiar en uno

- `websites` limita la página, no el plugin. Un plugin con el permiso `Net` puede acceder a cualquier sitio web.
- Un plugin que necesita `--allow-ffi` contiene código C, que ningún permiso limita. Añádelo solo si confías en su autor.
- Indica un commit exacto, como arriba, para que nadie pueda cambiar el plugin más tarde.

## Crea uno

Copia [oxy-plugin-example](https://github.com/mysbryce/oxy-plugin-example) y cambia sus funciones.
