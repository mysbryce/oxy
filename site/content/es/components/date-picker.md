# Date picker

Un botón con un día escrito que abre un [calendario](calendar.md).

![Un calendario abierto debajo de un botón](pictures/date-picker.png)

[code]

Recibe los mismos dos textos que un calendario: el día elegido y el mes que se muestra. Un clic en un día lo cierra.

## En un formulario

![Un nombre encima de un selector de fecha sin día](pictures/date-picker-field.png)

[code]

El día se muestra como `2026-12-24`, que es igual en todos los países. Para otro formato, haz un [popover](popover.md) con un calendario dentro, y escribe lo que quieras en su botón.

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `day` | el día elegido como `"2026-12-24"`, o `""` |
| `month` | el mes que se muestra, como `"2026-12"` |
| `onMonth` | el mensaje para otro mes |
| `placeholder` | lo que muestra sin un día: `Choose a day` |
| `words` | los nombres en otro idioma, como en un [calendario](calendar.md) |
| `onChange` | recibe otro día |

## Teclado

| Tecla | Qué hace |
|---|---|
| Enter, Space | lo abre, y elige el día |
| Tab | recorre los días |
| Escape | lo cierra |

## Su aspecto

`.oxy-days` es el panel, y lo demás es igual que en un [calendario](calendar.md):

[code]
