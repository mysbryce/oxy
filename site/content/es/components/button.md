# Button

Ejecuta algo cuando se hace clic en él, o cuando se pulsa Enter o Space sobre él.

![Botones en las seis variantes](pictures/button.png)

[code]

El que no tiene variante es el que más destaca, así que úsalo una vez en cada lugar, para aquello que la persona ha venido a hacer.

## Tamaños

![Un botón pequeño, uno normal y uno grande](pictures/button-size.png)

[code]

## Con un símbolo

![Botones con un símbolo después del texto, antes de él, y solo](pictures/button-symbol.png)

[code]

Los hijos van después del texto del propio botón. Para poner un símbolo primero, deja ese texto vacío y añade las palabras como un `span`. Un botón que solo tiene un símbolo necesita un `ariaLabel`, porque un lector de pantalla no tiene otra cosa que decir.

## Desactivado u ocupado

![Un botón desactivado, y uno con un spinner](pictures/button-off.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `text` | las palabras que lleva, y el primer argumento |
| `onClick` | el mensaje para `update`. Sin él, el botón no se puede pulsar, salvo en un [formulario](form.md) |
| `variant` | `secondary`, `outline`, `ghost`, `danger` o `link` |
| `size` | `small`, `large`, o `icon` para uno cuadrado |
| `disabled` | `true` lo deja pálido, y no recibe clics ni teclas |
| `title` | un [tooltip](tooltip.md) |
| `value` | lo que recibe un `onChange` que lo rodea, como en un [grupo de toggles](toggle-group.md) |

## Su aspecto

Una variante no es más que un nombre por el que pregunta un archivo de estilo, así que una app puede tener más:

[code]
