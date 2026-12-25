# Usa Vite, React y TypeScript

Oxy funciona con cualquier herramienta web, porque solo carga el resultado. La herramienta tiene su propia carpeta, así que sus comandos, la configuración del editor y sus paquetes funcionan como siempre.

[code]

## Configuración

Necesitas [Node.js](https://nodejs.org). Ejecuta `oxy create`, elige Webview y después un framework. Oxy toma esa plantilla de [Vite](https://vite.dev/), pone en ella una app pequeña que usa tu estado y tus mensajes, e instala los paquetes. `oxy create my-app --vite react-ts` hace lo mismo sin preguntas. Estos son los nombres de las plantillas:

| Framework | TypeScript | JavaScript |
|---|---|---|
| React | `react-ts` | `react` |
| React + React Compiler | `react-compiler-ts` | `react-compiler` |
| Vue | `vue-ts` | `vue` |
| Svelte | `svelte-ts` | `svelte` |
| Solid | `solid-ts` | `solid` |
| Preact | `preact-ts` | `preact` |
| Lit | `lit-ts` | `lit` |
| Qwik | `qwik-ts` | `qwik` |
| Sin framework | `vanilla-ts` | `vanilla` |

Los comandos de la herramienta están en `src-oxy/oxy.json`:

[code]

Las rutas parten de `src-oxy/` y los comandos se ejecutan en `src-webview/`. Ahora `oxy dev` inicia Vite y muestra su página, que cambia cada vez que guardas. `oxy build` ejecuta `build` y empaqueta la carpeta que indica `page`.

Para usar otra herramienta, pon sus archivos en `src-webview/` y cambia estos comandos.

## Añade Oxy a una página que ya tienes

En la carpeta de un proyecto web, `oxy init` añade una sola carpeta, `src-oxy/`, y no cambia nada más:

[code]

Lee `package.json` para encontrar la herramienta web, sus comandos y el gestor de paquetes, y los escribe en `src-oxy/oxy.json`. Conoce Vite, SvelteKit, Next.js, Nuxt, Astro, Angular, Create React App y Vue CLI. Mira lo que muestra, porque tu proyecto puede usar otro puerto u otra carpeta.

La página tiene entonces el objeto `oxy`, como explica [Muestra una página web](webview.md). En un navegador normal no existe, así que compruébalo antes con `if (window.oxy)` si la página también debe funcionar allí.

Una app no tiene servidor web. Una herramienta que también crea un servidor, como Next.js o SvelteKit, tiene que escribir sus páginas como archivos.

## Tipos a partir de Blood

`types` indica un archivo, y `oxy` escribe en él los tipos de TypeScript de tu estado y tus mensajes. Este código Blood

[code]

se convierte en estos tipos:

[code]

Así el editor conoce todos los campos y mensajes. Si `build` ejecuta antes `tsc`, un mensaje equivocado detiene la compilación:

[code]

## Usa el estado en React

[code]

Una app nueva ya tiene esto en `src/App.tsx`, y los demás frameworks tienen lo mismo a su manera. Un componente llama a `useOxyState()` y envía mensajes con `oxy.send({ Toggle: task.id })`. La app completa, con pruebas, está en [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react).
