# Usa Vite, React y TypeScript

Oxy funciona con cualquier herramienta web, porque solo carga el resultado. La herramienta tiene su propia carpeta, así que sus comandos, la configuración del editor y sus paquetes funcionan como siempre.

[code]

## Configuración

1. Crea una app: `oxy new my-app --webview`.
2. Borra `src-webview/` y crea un proyecto de Vite con ese nombre: `npm create vite@latest src-webview`. Después ejecuta `npm install` dentro.
3. Escribe los comandos de la herramienta en `src-oxy/oxy.json`:

[code]

Las rutas parten de `src-oxy/` y los comandos se ejecutan en `src-webview/`. Ahora `oxy dev` inicia Vite y muestra su página, que cambia cada vez que guardas. `oxy build` ejecuta `build` y empaqueta la carpeta que indica `page`.

## Tipos a partir de Blood

`types` indica un archivo, y `oxy` escribe en él los tipos de TypeScript de tu estado y tus mensajes. Este código Blood

[code]

se convierte en estos tipos:

[code]

Así el editor conoce todos los campos y mensajes. Si `build` ejecuta antes `tsc`, un mensaje equivocado detiene la compilación:

[code]

## Usa el estado en React

[code]

Un componente llama a `useOxyState()` y envía mensajes con `oxy.send({ Toggle: task.id })`. La app completa, con pruebas, está en [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react).
