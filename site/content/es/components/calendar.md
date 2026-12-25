# Calendar

Un mes, para elegir un día en él.

![Diciembre de 2026, y está elegido el día 24](pictures/calendar.png)

[code]

La app guarda dos textos: `s.day` es el día elegido, como `"2026-12-24"`, y `s.month` el mes que se muestra, como `"2026-12"`. Las flechas envían `Month`, y un clic en un día envía `Day`. En un formulario, un [selector de fecha](date-picker.md) ocupa menos espacio.

## En otro idioma

`CalendarWords` tiene los nombres, separados por comas, y el día en que empieza la semana, donde 0 es el domingo:

![El mismo mes en español](pictures/calendar-words.png)

[code]

## Lo que recibe

| Nombre | Qué hace |
|---|---|
| `day` | el día elegido como `"2026-12-24"`, o `""` |
| `month` | el mes que se muestra, como `"2026-12"` |
| `onMonth` | el mensaje para otro mes |
| `words` | los nombres en otro idioma |
| `onChange` | recibe otro día |

## Su aspecto

| Parte | Qué es |
|---|---|
| `.oxy-calendar` | el mes entero |
| `.oxy-month` | la línea con las flechas |
| `.oxy-week` | una fila de días |
| `button.oxy-day`, `span.oxy-day` | un día, también con `:checked`, y el nombre de uno |
