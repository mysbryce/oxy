# แต่ง style ให้หน้าต่าง native

ไฟล์ `.style` บอกว่า element หน้าตาเป็นอย่างไร เขียนเหมือน CSS และรองรับเฉพาะส่วนที่แอปเดสก์ท็อปต้องใช้ `oxy` จะอ่านไฟล์ `.style` ทุกไฟล์ในโฟลเดอร์ของแอป

[code]

ถ้าเขียนผิด `oxy dev` และ `oxy build` จะหยุด แล้วบอกว่าผิดที่บรรทัดไหน

## Selector

| เขียนว่า | หมายถึง |
|---|---|
| `button`, `.card`, `#save` | tag, class, id |
| `[variant=outline]`, `[type=...]`, `[role=...]`, `[size=...]`, `[side=...]`, `[orientation=...]` | prop |
| `:hover`, `:active`, `:checked`, `:disabled` | สถานะ |
| `:first-child`, `:last-child` | ตัวแรกหรือตัวสุดท้ายใน parent |
| `.card p`, `.card > p` | อยู่ข้างใน, อยู่ข้างในชั้นเดียว |
| `h1, h2` | ทั้งสองอย่าง |

`body` คือตัวหน้าต่าง

## ชื่อที่ใช้ได้

| เรื่อง | ชื่อ |
|---|---|
| ตำแหน่ง | `flex-direction`, `justify-content`, `align-items`, `flex-grow`, `gap`, `padding`, `overflow` |
| ขนาด | `width`, `height`, `min-width`, `max-width`, `min-height`, `max-height` |
| หน้าตา | `background`, `color`, `border-color`, `border-width`, `border-radius`, `box-shadow`, `opacity` |
| ข้อความ | `font-family`, `font-size`, `font-weight`, `text-align` |
| หน้าต่าง | `app-region: drag` สำหรับส่วนที่ใช้ลากหน้าต่าง |

ขนาดมีหน่วยเป็น `px` สำหรับ `width` และ `height` ค่า `100%` คือเต็มพื้นที่ที่มี ส่วน `fit-content` คือเท่าที่เนื้อหาต้องใช้ `padding` และ `border-radius` ใส่ได้หนึ่งถึงสี่ค่า และแต่ละด้านแต่ละมุมก็มีชื่อของตัวเอง เช่น `padding-left` และ `border-top-left-radius` ส่วน `overflow` เป็น `auto` เพื่อให้เลื่อนได้ หรือ `hidden` เพื่อตัดส่วนที่เกินทิ้ง สีเขียนแบบไหนก็ได้ที่ CSS มี ทั้ง hex, `rgb()`, `hsl()`, `oklch()` หรือชื่อสี

## กฎไหนชนะ

ธีมของ Oxy อ่อนสุด รองลงมาคือไฟล์ style ของคุณ และ prop บน element แรงสุด `.background("red")` บน element จึงเป็นสีแดงเสมอ

## ฟอนต์

วางไฟล์ฟอนต์ไว้ในโฟลเดอร์ของแอป แล้วประกาศชื่อครั้งเดียว `oxy build` จะแพ็กไปให้ด้วย

[code]

`monospace` คือฟอนต์สำหรับโค้ดของระบบ ถ้าไม่ใส่ `font-family` ข้อความจะใช้ฟอนต์ปกติของระบบ

## ส่วนที่ระบบกำหนด

กรอบรอบตัวควบคุมที่กำลังถูกโฟกัสจะเป็นสีเดียวกับข้อความของมัน ส่วนช่องข้อความว่าง ๆ ที่ไม่มี `placeholder` จะแสดงชื่อของตัวเอง
