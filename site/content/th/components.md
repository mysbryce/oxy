# Component

แอป native มี component ให้ใช้ราว 40 ตัว ทุกตัวใช้คีย์บอร์ดและโปรแกรมอ่านหน้าจอได้ และดูดีได้เลยโดยไม่ต้องแต่ง style

## ปุ่ม

![ปุ่มแบบต่าง ๆ ปุ่มสลับ และเมนู](pictures/actions.png)

[code]

`variant` มี `secondary`, `outline`, `ghost`, `danger` และ `link` ถ้าอยากให้หลายปุ่มติดกันเป็นชุด ใช้ `button_group`

## ฟอร์ม

![ฟอร์มที่มีปฏิทินและแถบเลื่อน](pictures/forms.png)

[code]

`input` เป็นได้ทั้งช่องข้อความ `checkbox` สวิตช์ (`role: "switch"`) และแถบเลื่อน (`type: "range"`) ส่วน `field` ใส่ชื่อไว้เหนือตัวควบคุม และใส่คำอธิบายหรือข้อผิดพลาดไว้ด้านล่าง

Element ที่มี `onChange` จะได้ `value` ของสิ่งที่ถูกคลิกข้างในมัน ดังนั้นรายการ กลุ่มปุ่มตัวเลือก แท็บ หรือเมนู ใช้ message ตัวเดียวก็พอ

## เนื้อหา

![แท็บ ตาราง ข้อความแจ้ง และการ์ด](pictures/content.png)

[code]

ที่มีอีกคือ `sidebar`, `breadcrumb`, `pagination`, `accordion`, `avatar`, `empty`, `spinner`, `skeleton`, `hr` และ `kbd`

## สิ่งที่ลอยอยู่หน้าหน้าต่าง

![กล่องโต้ตอบที่อยู่ด้านหน้าหน้าต่าง](pictures/windows.png)

[code]

เมนูกับ popover เปิดปิดได้เอง กด Escape เพื่อปิด และใช้ปุ่มลูกศรเลื่อนในเมนู `o.hover_card` รับของสองอย่างเหมือน `o.popover` แล้วแสดงอย่างที่สองตอนเมาส์ชี้ค้างอยู่ที่อย่างแรก แต่คีย์บอร์ดเข้าไปไม่ถึง ข้อมูลในนั้นจึงต้องหาจากที่อื่นได้ด้วย ถ้าใส่ `side: "right"` กล่องโต้ตอบจะไปอยู่ด้านขวา ส่วน `title: "text"` ใส่กับ element ไหนก็ได้ จะกลายเป็น tooltip ของตัวนั้น

## ทั้งหมดที่มี

| ใช้กับ | Component |
|---|---|
| ปุ่ม | `button`, `button_group`, `toggle`, `toggle_group` |
| ฟอร์ม | `field`, `input`, `input_group`, `select`, `combobox`, `radio_group`, `calendar`, `date_picker` |
| การแบ่งหน้า | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details` |
| เนื้อหา | `card`, `item`, `table`, `badge`, `avatar`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `kbd`, `code`, `a`, `i` |
| สิ่งที่ลอยอยู่หน้าหน้าต่าง | `dialog`, `menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` ใช้แสดงสัญลักษณ์ ส่วน `command` คือช่องค้นหาที่มีรายการคำสั่งให้เลือก

## เปลี่ยนหน้าตา

ทุก component มี class ที่ขึ้นต้นด้วย `oxy-` แก้ได้จากไฟล์ `.style` และจะเพิ่ม variant ของตัวเองก็ได้:

[code]

## สัญลักษณ์

`o.i("star")` วาดสัญลักษณ์ ส่วน `.child(o.i("star"))` ใส่สัญลักษณ์ลงในปุ่ม ชื่อที่ใช้ได้มีดังนี้:

[code]

## ทำ component เอง

Component คือฟังก์ชันที่คืนค่าเป็น element:

[code]

`blood map --sig 'oxy.native.*'` แสดง component ทั้งหมดพร้อมค่าที่รับ และ [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) มีตัวอย่างของทุกตัว

ตอนนี้ยังไม่มีช่องข้อความหลายบรรทัด และยังไม่มี element สำหรับรูปภาพ
