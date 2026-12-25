# Input OTP

Un campo para un código corto, con una casilla para cada letra o dígito.

![Seis casillas, y tres de ellas tienen un dígito](pictures/input-otp.png)

[code]

El primer argumento es la longitud del código. Se puede pegar un código de una vez, y los espacios y los guiones que tenga no cuentan. Cuando está el último carácter, `update` puede comprobarlo enseguida:

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `length` | cuántas casillas tiene, y el primer argumento |
| `value` | lo que hay en ellas hasta ahora |
| `onChange` | recibe el código entero hasta ahora, nunca más largo que `length` |
| `ariaLabel` | su nombre para un lector de pantalla, cuando no está en un [field](field.md) |
| `disabled` | lo desactiva |

## Su aspecto

[code]

`:checked` es la casilla que toca ahora.
