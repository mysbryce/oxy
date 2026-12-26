# Crea instaladores

`oxy build` genera la versión final de tu app y la empaqueta. No necesita otras herramientas.

| | Windows | Linux |
|---|---|---|
| Instalador con ventana | `my-app-1.0.0-setup.exe` | |
| Instalador | `my-app-1.0.0.msi` | `my-app_1.0.0_amd64.deb` |
| Portátil: descomprime y abre la app | `my-app-1.0.0-portable.zip` | `my-app-1.0.0-amd64.tar.gz` |
| Solo la app, en una carpeta | `my-app/` | `my-app/` |

Están en la carpeta `release`, que en una app con webview se encuentra dentro de `src-oxy/`. Para crear solo un tipo, indica cuál: `oxy build setup`, `msi`, `deb` o `portable`. Cada sistema genera sus propios archivos, así que ejecútalo una vez en Windows y otra en Linux.

## Lo que ve la gente

| Dónde | Qué |
|---|---|
| `title`, `publisher` y `description` en `oxy.json` | el nombre y los textos |
| `icon.png`, de 256 x 256 píxeles | la imagen de la ventana, la bandeja y la lista de apps |
| `version` en `package.blood` | la versión. Un instalador más nuevo sustituye una app antigua, y uno más antiguo se niega a instalarse |

## Qué archivo distribuir

En Windows, pon `setup.exe` en tu sitio web. Muestra una ventana, instala la app solo para esa persona y la abre, así que nadie necesita ser administrador. El `.msi` contiene la misma app y está pensado para empresas que la instalan en muchos equipos.

> [!NOTE]
> Oxy todavía no firma los archivos, así que Windows avisa antes de abrir una app que no conoce.

## Diseña la ventana del instalador

[code]

Esto crea la carpeta `installer/`, una pequeña app de Oxy con el mismo front end que la tuya. Entra en ella, ábrela con `oxy dev` y cambia lo que quieras. Mientras no lleve una app dentro, solo simula la instalación y no instala nada. El siguiente `oxy build` la usará.
