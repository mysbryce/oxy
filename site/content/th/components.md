# Component

แอป native มี component ให้ใช้กว่า 50 ตัว ตั้งแต่ปุ่มไปจนถึงกราฟ ทุกตัวใช้คีย์บอร์ดและโปรแกรมอ่านหน้าจอได้ และดูดีได้เลยโดยไม่ต้องแต่ง style

แต่ละตัวมีหน้าของตัวเอง พร้อมภาพ ตัวอย่าง และค่าที่รับ ตัว component เองเป็นฟังก์ชันของ `o` จึงวางได้ทุกที่ที่วาง element ได้:

[code]

Element ที่มี `onChange` จะได้ `value` ของสิ่งที่ถูกคลิกข้างในมัน ดังนั้นรายการ กลุ่มปุ่มตัวเลือก แท็บ หรือเมนู ใช้ message ตัวเดียวก็พอ

## ปุ่ม

- [Button](components/button.md)
- [Button group](components/button-group.md)
- [Toggle](components/toggle.md)
- [Toggle group](components/toggle-group.md)

## ฟอร์ม

- [Form](components/form.md)
- [Field](components/field.md)
- [Input](components/input.md)
- [Input group](components/input-group.md)
- [Number input](components/number-input.md)
- [Input OTP](components/input-otp.md)
- [Checkbox](components/checkbox.md)
- [Switch](components/switch.md)
- [Radio group](components/radio-group.md)
- [Select](components/select.md)
- [Combobox](components/combobox.md)
- [Slider](components/slider.md)
- [Calendar](components/calendar.md)
- [Date picker](components/date-picker.md)

ตอนนี้ยังไม่มีช่องกรอกหลายบรรทัด ต้องรอให้ Blood ทำได้ก่อน ([blood#2249](https://github.com/anomalyco/blood/issues/2249))

## หน้าและเมนู

- [Tabs](components/tabs.md)
- [Sidebar](components/sidebar.md)
- [Breadcrumb](components/breadcrumb.md)
- [Pagination](components/pagination.md)
- [Navigation menu](components/navigation-menu.md)
- [Accordion](components/accordion.md)
- [Carousel](components/carousel.md)
- [Resizable](components/resizable.md)

## เนื้อหา

- [Card](components/card.md)
- [Item](components/item.md)
- [Log](components/log.md)
- [Table](components/table.md)
- [Data table](components/data-table.md)
- [Badge](components/badge.md)
- [Avatar](components/avatar.md)
- [Chart](components/chart.md)
- [Image](components/image.md)
- [Alert](components/alert.md)
- [Empty](components/empty.md)
- [Progress](components/progress.md)
- [Spinner](components/spinner.md)
- [Skeleton](components/skeleton.md)
- [Separator](components/separator.md)
- [Kbd](components/kbd.md)
- [Link](components/link.md)
- [Symbol](components/symbol.md)

## ลอยหน้าหน้าต่าง

- [Dialog](components/dialog.md)
- [Alert dialog](components/alert-dialog.md)
- [Drawer](components/drawer.md)
- [Menu](components/menu.md)
- [Context menu](components/context-menu.md)
- [Menubar](components/menubar.md)
- [Popover](components/popover.md)
- [Hover card](components/hover-card.md)
- [Tooltip](components/tooltip.md)
- [Toast](components/toast.md)
- [Command](components/command.md)

## เปลี่ยนหน้าตา

Component สร้างจาก element ชุดเดียวกับที่คุณใช้ และหน้าตาของมันคือกฎในไฟล์ style ของ Oxy เอง กฎของคุณแรงกว่า จึงเปลี่ยนได้ทุกอย่าง

ถ้าจะเปลี่ยนแค่จุดเดียว ใช้ prop หรือเรียกชื่อเดียวกันต่อท้าย ถ้าเป็นเมนูหรือ popover ค่าเหล่านี้จะไปลงที่แผงที่เปิดออกมา:

[code]

ถ้าจะเปลี่ยนทั้งแอป เขียนกฎในไฟล์ `.style` ทุก component มี class ที่ขึ้นต้นด้วย `oxy-` และหน้าของแต่ละตัวบอกไว้ว่าชื่ออะไร ส่วน `variant` กับ `size` ตั้งชื่ออะไรก็ได้:

[code]

หน้า [Style](style.md) มีทุกอย่างที่เขียนในกฎได้ ส่วนกฎทั้งหมดของ Oxy อยู่ใน [component_theme.blood](https://github.com/mysbryce/oxy/blob/main/pkg/oxy/native/look/component_theme.blood) เปิดอ่านหรือคัดลอกไปใช้ได้เลย

## ทำ component เอง

Component คือฟังก์ชันที่คืนค่าเป็น element:

[code]

`blood map --sig 'oxy.native.*'` แสดง component ทั้งหมดพร้อมค่าที่รับ และ [examples/components](https://github.com/mysbryce/oxy/tree/main/examples/components) มีตัวอย่างของทุกตัว
