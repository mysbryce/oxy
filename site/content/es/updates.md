# Actualizaciones y enlaces

## Deja que la app se actualice

Una app instalada puede descargar su siguiente versión, comprobar que viene de ti y sustituirse a sí misma. Los archivos pueden estar en cualquier servidor web o en tus releases de GitHub.

1. Ejecuta `oxy key` una vez. Crea la clave que firma tus versiones y muestra dos líneas para `oxy.json`: la dirección de tus archivos y la parte pública de la clave.
2. Añade un `Dep` de `oxy.update` en `package.blood`, escrito como el de `oxy.desktop`.
3. Reserva un lugar para las actualizaciones en el estado y en los mensajes:

[code]

`oxy build` escribe `UPDATES`, y `main` proporciona `oxy.update.UpdateSys`.

> [!WARNING]
> Guarda una copia de la clave. Sin ella, las apps que la gente ya tiene no se pueden actualizar.

| Mensaje | Qué hace |
|---|---|
| `.Update(.Check)` | busca una versión nueva |
| `.Update(.Install)` | la instala y vuelve a abrir la app |

`s.updates.step` indica qué mostrar: `Checking`, `Newest`, `Ready`, `Loading` o `Failed`. Para buscar en cada arranque, llama a `oxy.send(Msg.Update(.Check))` en `main`, antes de `run`.

Para cada versión, aumenta `version` en `package.blood`, ejecuta `oxy build` en cada sistema y pon los instaladores y los archivos `update-*.json` en esa dirección. En Linux, la app tiene que haberse instalado con el `.deb`, y el sistema pide una contraseña.

## Abre la app desde un enlace

Con `"links": "my-app"` en `oxy.json`, la app instalada abre enlaces como `my-app://open?id=5`. Llama a esto en `main`, antes de `run`, y `update` recibirá cada enlace como un mensaje:

[code]

Si la app ya está abierta, también recibe el enlace y no se abre una segunda. Cualquier sitio web puede crear un enlace así, de modo que comprueba lo que contiene antes de usarlo.
