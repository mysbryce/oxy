# ใช้ Vite, React และ TypeScript

Oxy ใช้กับเครื่องมือเว็บอะไรก็ได้ เพราะโหลดแค่ผลลัพธ์ที่ได้ เครื่องมือเว็บมีโฟลเดอร์ของตัวเอง คำสั่ง การตั้งค่าของ editor และแพ็กเกจต่าง ๆ จึงใช้ได้ตามปกติ

[code]

## ตั้งค่า

1. สร้างแอปด้วย `oxy new my-app --webview`
2. ลบ `src-webview/` แล้วสร้างโปรเจกต์ Vite ในชื่อเดิมด้วย `npm create vite@latest src-webview` จากนั้นรัน `npm install` ข้างในนั้น
3. ใส่คำสั่งของเครื่องมือเว็บใน `src-oxy/oxy.json`:

[code]

ที่อยู่ไฟล์นับจาก `src-oxy/` ส่วนคำสั่งรันใน `src-webview/` ทีนี้ `oxy dev` จะเปิด Vite แล้วแสดงหน้าเว็บให้ พอคุณบันทึกไฟล์ หน้าก็เปลี่ยนตาม ส่วน `oxy build` จะรันคำสั่งใน `build` แล้วแพ็กโฟลเดอร์ที่ระบุไว้ใน `page`

## Type จาก Blood

`types` คือชื่อไฟล์ที่ `oxy` จะเขียน type ของ TypeScript ลงไป ทั้งของ state และ message โค้ด Blood นี้

[code]

จะได้ type แบบนี้:

[code]

จากนั้น editor จะรู้จักทุก field และทุก message ถ้าให้ `build` รัน `tsc` ก่อน เวลาส่ง message ผิด build ก็จะหยุด:

[code]

## ใช้ state ใน React

[code]

ใน component ให้เรียก `useOxyState()` และส่ง message ด้วย `oxy.send({ Toggle: task.id })` แอปเต็ม ๆ พร้อม test อยู่ที่ [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react)
