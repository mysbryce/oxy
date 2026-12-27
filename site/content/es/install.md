# Instala Oxy

Oxy es un solo comando, `oxy`, y unos pocos paquetes de Blood que tu app descarga por su cuenta. Necesitas Blood y un compilador de C.

> [!WARNING]
> Blood está en una fase pre-alpha temprana y cambia a menudo. Oxy funciona con la versión 0.0.25. Usa exactamente esa.

## Qué necesitas

::: windows
- Windows 10 u 11 de 64 bits
- Blood 0.0.25, instalado como explica [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md)
- Clang 16 o posterior, y Visual Studio Build Tools con la carga de trabajo de C++ y un SDK de Windows

Windows ya incluye WebView2, que es lo que usan las apps con webview.
:::
::: linux
- Ubuntu 24.04 o un sistema parecido
- Blood 0.0.25, instalado como explica el [README de Blood](https://github.com/anomalyco/blood#readme)
- Clang y los archivos de desarrollo del webview:

[code]

Una app nativa necesita otros paquetes y la versión 29 de [wgpu-native](https://github.com/gfx-rs/wgpu-native), que dibuja con Vulkan. Usa solo su archivo `.a`, como aquí. Así pasa a formar parte de tu app y nadie tiene que instalarlo:

[code]

Fedora todavía no funciona.
:::
::: macos
Oxy todavía no funciona en macOS. Está previsto, con WKWebView para las páginas y Metal para las apps nativas.
:::

## Consigue el comando

Descarga `oxy` de la [última versión](https://github.com/mysbryce/oxy/releases/latest) y ponlo junto a `blood`, en una carpeta que ya está en tu `PATH`:

::: windows
[code]
:::
::: linux
[code]
:::

También puedes compilarlo desde el código fuente. En Linux, quita `.exe`.

[code]

## Comprueba que funciona

`oxy doctor` busca todo lo de la lista de arriba en tu equipo y dice cómo conseguir lo que falta.

[code]

Se abre una ventana pequeña con un contador. La primera vez tarda más, porque Blood tiene que compilarlo todo.

## Si no funciona

| Lo que ves | Qué hacer |
|---|---|
| `refused external package "ui"` | Visual Studio está fuera de `Program Files`. Usa su Developer PowerShell. |
| `There is no package.blood here` | Entra primero en la carpeta de tu app. |
| La app necesita `libwebkitgtk` | Instala el paquete de la lista de arriba. |
| Blood se detiene con un error de `clang`, del enlazador o de una cabecera | Ejecuta `oxy doctor`. Dice lo que falta. |
