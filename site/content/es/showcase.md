# Ejemplos

Apps hechas con Oxy, con todo su código. Léelas, ejecútalas o empieza la tuya a partir de una.

## Appchat

Un chat con todas las personas del mismo servidor. La ventana es nativa, los mensajes viajan por un WebSocket y el servidor los guarda en SQLite.

![El chat, con mensajes de tres personas. Los propios son azules y están a la derecha](pictures/appchat.png)

Todo está escrito en Blood: la app, el servidor y los mensajes entre los dos. El código está en [mysbryce/oxy-example-appchat](https://github.com/mysbryce/oxy-example-appchat).

### Pruébala

Necesitas [Oxy](install.md) en Windows. Inicia el servidor:

[code]

Después, abre la app en una segunda terminal, y otra vez en una tercera si quieres hablar contigo mismo:

[code]

### Qué puedes aprender de ella

| En la app | Cómo funciona |
|---|---|
| La ventana nunca espera a la red | La conexión tiene [su propio hilo](messages.md#work-that-takes-long), y `oxy.send` trae las novedades |
| Enter envía un mensaje | El campo y el botón están en un [formulario](components/form.md) |
| La lista se queda en el mensaje más reciente | Es un [registro](components/log.md) |
| Tu nombre sigue ahí la próxima vez | Lo guardan los [ajustes](desktop.md) |
| Una prueba entra y habla como una persona | [`oxy.native.check`](testing.md) usa la ventana real, con un servidor real |

El servidor es un programa pequeño sin ventana. Un solo bucle atiende a todos, y tres sentencias SQL guardan los mensajes.

> [!WARNING]
> Es un ejemplo para una red en la que confías. El chat no tiene contraseñas ni cifrado propio.

## Tu app

¿Has hecho algo con Oxy? [Abre un issue](https://github.com/mysbryce/oxy/issues/new/choose) con un enlace y una imagen, y también podrá estar aquí.
