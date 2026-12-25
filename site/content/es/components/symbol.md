# Symbol

Un dibujo pequeño que se pide por su nombre, tan grande como el texto que lo rodea.

![Una carpeta, una estrella y una campana](pictures/symbol.png)

[code]

Un lector de pantalla se salta los símbolos, así que un botón que solo tiene un símbolo necesita un `ariaLabel`.

## Todos

![Todos los símbolos con su nombre](pictures/symbol-all.png)

[code]

Así se ven en Windows. En Linux, Blood los dibuja con caracteres normales, así que algunos son más sencillos: ahí, `magnifyingglass` es un `?`.

`chevron.forward` y `chevron.backward` son nuestros. Señalan hacia donde va el texto y de donde viene, también en una ventana que va [de derecha a izquierda](../style.md).

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `name` | uno de los nombres de arriba, y el primer argumento |
| `fontSize` | lo grande que es |
| `color` | su color |
