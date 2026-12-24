# Component

แอป native มี component ให้ใช้กว่า 50 ตัว ทุกตัวใช้คีย์บอร์ดและโปรแกรมอ่านหน้าจอได้ และดูดีได้เลยโดยไม่ต้องแต่ง style

## ปุ่ม

![ปุ่มแบบต่าง ๆ ปุ่มสลับ และเมนู](pictures/actions.png)

[code]

`variant` มี `secondary`, `outline`, `ghost`, `danger` และ `link`

ถ้าอยากให้หลายปุ่มติดกันเป็นชิ้นเดียว ใช้ `button_group` ข้างในใส่ข้อความ ช่องกรอก หรือเมนูก็ได้ ส่วน `orientation: "vertical"` จะเรียงจากบนลงล่าง ถ้าใส่ `value` ปุ่มที่มีค่าตรงกันจะแสดงว่าถูกเลือกอยู่:

[code]

## ฟอร์ม

![ฟอร์มที่มีปฏิทินและแถบเลื่อน](pictures/forms.png)

[code]

`field` ใส่ชื่อไว้เหนือตัวควบคุม และใส่คำอธิบายหรือข้อผิดพลาดไว้ด้านล่าง ถ้าใส่ `orientation: "horizontal"` ตัวควบคุมจะย้ายไปอยู่ด้านขวา ส่วนแถบเลื่อนคือ `input` ที่มี `type: "range"`

[code]

`variant: "card"` ใส่กรอบรอบ checkbox สวิตช์ หรือปุ่มตัวเลือก ส่วนข้อความที่อยู่หลัง prop จะเป็นบรรทัดที่สอง

### กลุ่ม

![ช่องกรอกและปุ่มที่รวมเป็นกลุ่ม](pictures/groups.png)

`input_group` คือกรอบเดียวที่ล้อมช่องกรอกกับของที่ใช้คู่กัน เขียนแต่ละส่วนเรียงตามลำดับที่คนเห็น ส่วน `addon` มีพื้นหลังของตัวเอง ใช้กับหัวหรือท้ายกลุ่ม:

[code]

`search`, `address`, `email` และ `price` เป็น input จะใส่ `select` หรือ `menu` แทนก็ได้ ถ้าใส่ `disabled: true` ที่กลุ่ม จะมีผลกับทุกอย่างข้างใน

Element ที่มี `onChange` จะได้ `value` ของสิ่งที่ถูกคลิกข้างในมัน ดังนั้นรายการ กลุ่มปุ่มตัวเลือก แท็บ หรือเมนู ใช้ message ตัวเดียวก็พอ

## เนื้อหา

![แท็บ และการ์ดที่มีข้อมูลคน ป้าย และแถบความคืบหน้า](pictures/content.png)

[code]

`data_table` คือ `table` ที่คลิกหัวตารางเพื่อเรียงข้อมูลได้ แอปจะได้ `name` หรือ `-name` ถ้าเรียงกลับทาง แล้วเรียงแถวเอง:

[code]

แต่ละแถวใน `rows` คือ `o.tr` ที่มี `o.td` ครบทุกคอลัมน์ ใส่ `checked: true` เพื่อบอกว่าแถวนั้นถูกเลือกอยู่

### กราฟ

![กราฟแท่งของผลไม้สองชนิด และตัวเลขของเดือนหนึ่ง](pictures/charts.png)

[code]

`type` เป็น `bar`, `line`, `area` หรือ `pie` ส่วน `variant: "stacked"` จะซ้อนแท่งของเดือนเดียวกันไว้ด้วยกัน กราฟวงกลมมีตัวเลขเดียวในแต่ละชุดข้อมูล และไม่มีป้ายกำกับ

`percent` คือฟังก์ชันในแอปของคุณที่รับ `f32` แล้วคืนข้อความ เช่น `62 %` ถ้าไม่ใส่ก็จะเห็นเป็นตัวเลขธรรมดา ตัวเลขไหนไม่มีข้อมูล ให้เขียน `std.f32.NAN`

พอวางเมาส์บนเดือนไหน ตัวเลขของเดือนนั้นก็จะขึ้นมา ส่วนโปรแกรมอ่านหน้าจอจะอ่านให้ครบทุกตัว

## แบ่งพื้นที่

![เมนูนำทางที่เปิดอยู่ พื้นที่สองส่วนที่มีเส้นคั่น และ carousel](pictures/panels.png)

[code]

เส้นที่คั่นสองส่วนของ `resizable` ลากได้ ถ้าอยากให้แอปจำขนาดไว้ใช้ครั้งหน้า รับค่าจาก `onChange` แล้วบันทึกไว้ ส่วน `carousel` แสดงทีละชิ้น และ `s.slide` เริ่มนับที่ 1

`navigation_menu` รวมหน้าหลัก ๆ ของแอปไว้ ระหว่างที่เปิดอันหนึ่งอยู่ เลื่อนเมาส์หรือกดลูกศรซ้ายขวาเพื่อไปอันถัดไปได้เลย

## สิ่งที่ลอยอยู่หน้าหน้าต่าง

![กล่องโต้ตอบที่อยู่ด้านหน้าหน้าต่าง](pictures/windows.png)

[code]

เมนูกับ popover เปิดปิดได้เอง กด Escape เพื่อปิด และใช้ปุ่มลูกศรเลื่อนในเมนู ในเมนู `span` เป็นหัวข้อของบรรทัดที่อยู่ข้างใต้ และ `hr` เป็นเส้นคั่น ส่วน `title: "text"` ใส่กับ element ไหนก็ได้ จะกลายเป็น tooltip ของตัวนั้น

- `dialog` ใส่อะไรข้างในก็ได้ ส่วน `alert_dialog` ใช้กับคำถามที่ต้องตอบ คลิกข้างนอกจึงไม่ปิด
- `drawer` เลื่อนออกมาจากด้านที่บอกใน `side`: `left`, `right`, `top` หรือ `bottom` ส่วน `size` เป็น `small` หรือ `large` หรือจะกำหนด `width` เองก็ได้
- `menubar` คือเมนูที่เรียงเป็นแถว ใช้กับหน้าต่างที่มีแถบชื่อของตัวเอง หน้าต่างอื่นใช้เมนูของระบบได้ จากหน้า[ใช้ความสามารถของระบบ](desktop.md)
- `context_menu` รับของสองอย่างเหมือน `menu` แต่เปิดตรงจุดที่คลิกขวาบนอย่างแรก
- `hover_card` รับของสองอย่างเหมือนกัน แล้วแสดงอย่างที่สองตอนเมาส์ชี้ค้างอยู่ที่อย่างแรก

คีย์บอร์ดเข้าไม่ถึง `context_menu` กับ `hover_card` ของที่อยู่ในนั้นจึงต้องหาจากที่อื่นได้ด้วย

## ทั้งหมดที่มี

| ใช้กับ | Component |
|---|---|
| ปุ่ม | `button`, `button_group`, `toggle`, `toggle_group` |
| ฟอร์ม | `field`, `input`, `input_group`, `addon`, `checkbox`, `toggle_switch`, `radio_group`, `select`, `combobox`, `number_input`, `input_otp`, `calendar`, `date_picker` |
| การแบ่งหน้า | `tabs`, `sidebar`, `breadcrumb`, `pagination`, `accordion`, `details`, `navigation_menu`, `carousel`, `resizable`, `header`, `footer` |
| เนื้อหา | `card`, `item`, `table`, `data_table`, `badge`, `avatar`, `avatar_group`, `chart`, `img`, `alert`, `empty`, `progress`, `spinner`, `skeleton`, `hr`, `separator`, `kbd`, `code`, `a`, `i` |
| หน้าหน้าต่าง | `dialog`, `alert_dialog`, `drawer`, `menu`, `menubar`, `context_menu`, `popover`, `hover_card`, `toasts`, `command` |

`i` แสดงสัญลักษณ์ ส่วน `command` คือช่องค้นหาที่มีรายการคำสั่ง

## เปลี่ยนหน้าตา

Component สร้างจาก element ชุดเดียวกับที่คุณใช้ และหน้าตาของมันคือกฎในไฟล์ style ของ Oxy เอง กฎของคุณแรงกว่า จึงเปลี่ยนได้ทุกอย่าง

ถ้าจะเปลี่ยนแค่จุดเดียว ใช้ prop หรือเรียกชื่อเดียวกันต่อท้าย ถ้าเป็นเมนูหรือ popover ค่าเหล่านี้จะไปลงที่แผงที่เปิดออกมา:

[code]

ถ้าจะเปลี่ยนทั้งแอป เขียนกฎในไฟล์ `.style` ทุก component มี class ที่ขึ้นต้นด้วย `oxy-` และส่วนย่อยข้างในก็มีด้วย ส่วน `variant` กับ `size` ตั้งชื่ออะไรก็ได้:

[code]

| ส่วน | อยู่ตรงไหน |
|---|---|
| `.oxy-lines`, `.oxy-title` | สองบรรทัดของ `item`, `alert`, `toast` หรือตัวเลือกที่มีคำอธิบาย และบรรทัดแรกของมัน |
| `.oxy-choice` | ป้ายของ `checkbox`, `toggle_switch` หรือ `radio` ใช้กับ `:checked` ได้ด้วย |
| `.oxy-menu`, `.oxy-popover` | แผงของเมนูหรือ select และแผงของ popover |
| `.oxy-addon`, `.oxy-error` | หัวหรือท้ายของ `input_group` และข้อผิดพลาดใน `field` |
| `.oxy-handle`, `.oxy-dot`, `.oxy-slide` | เส้นคั่นของ `resizable` กับจุดและชิ้นที่แสดงอยู่ของ `carousel` |
| `.oxy-sort` | หัวตารางของ `data_table` ที่คลิกเรียงได้ |
| `.oxy-navigation-panel` | สิ่งที่เปิดออกมาใต้ `navigation_item` |
| `.oxy-series-1` ถึง `.oxy-series-8` | `color` ของแต่ละชุดข้อมูลใน `chart` เรียงตามลำดับ |

กฎทั้งหมดอยู่ใน [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) เปิดอ่านหรือคัดลอกไปแก้ได้เลย

## สัญลักษณ์

`o.i("star")` วาดสัญลักษณ์ ส่วน `.child(o.i("star"))` ใส่สัญลักษณ์ลงในปุ่ม ชื่อที่ใช้ได้มีดังนี้:

[code]

บน Linux Blood วาดสัญลักษณ์ด้วยตัวอักษรธรรมดา บางตัวจึงดูเรียบกว่า เช่น `magnifyingglass` จะเป็น `?`

`chevron.forward` และ `chevron.backward` เป็นของ Oxy เอง ชี้ไปทางที่ข้อความวิ่งไปและทางที่ข้อความเริ่ม ในหน้าต่างที่เรียง[จากขวาไปซ้าย](style.md)ก็ชี้ถูกทางด้วย

## ทำ component เอง

Component คือฟังก์ชันที่คืนค่าเป็น element:

[code]

`blood map --sig 'oxy.native.*'` แสดง component ทั้งหมดพร้อมค่าที่รับ และ [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) มีตัวอย่างของทุกตัว

ตอนนี้ยังไม่มีช่องข้อความหลายบรรทัด ต้องรอให้ Blood ทำได้ก่อน ([blood#2249](https://github.com/anomalyco/blood/issues/2249))
