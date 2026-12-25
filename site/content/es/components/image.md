# Image

Una imagen de un archivo PNG o JPEG.

![El logotipo de Oxy en dos tamaños](pictures/image.png)

[code]

`src` parte de la carpeta de la app, y `oxy build` se lleva la carpeta `assets`. También funciona una ruta completa, como la que da el [diálogo de archivos](../desktop.md).

Si solo escribes `width` o solo `height`, la imagen conserva su proporción. Sin ninguno de los dos, tiene el tamaño que dice el archivo.

## Una caja con una forma fija

`aspectRatio` reserva el espacio para algo, como un vídeo que aún se está cargando. Es la anchura dividida por la altura.

![Una caja de dieciséis de ancho por nueve de alto](pictures/image-ratio.png)

[code]

En un `img`, estira la imagen hasta que tenga esa forma.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `src` | el archivo |
| `alt` | lo que muestra la imagen, en palabras. Lo dice un lector de pantalla, y se muestra cuando no se puede leer el archivo |
| `width`, `height` | su tamaño |
| `borderRadius` | esquinas redondeadas |
