# ใช้ Vite, React และ TypeScript

Oxy ใช้กับเครื่องมือเว็บอะไรก็ได้ เพราะโหลดแค่ผลลัพธ์ที่ได้ เครื่องมือเว็บมีโฟลเดอร์ของตัวเอง คำสั่ง การตั้งค่าของ editor และแพ็กเกจต่าง ๆ จึงใช้ได้ตามปกติ

[code]

## ตั้งค่า

ต้องมี [Node.js](https://nodejs.org) ก่อน จากนั้นรัน `oxy create` เลือก Webview แล้วเลือก framework ทีนี้ Oxy จะดึง template นั้นมาจาก [Vite](https://vite.dev/) ใส่แอปเล็ก ๆ ที่ใช้ state กับ message ของคุณไว้ให้ แล้วติดตั้งแพ็กเกจให้ด้วย ถ้าไม่อยากให้ถาม ใช้ `oxy create my-app --vite react-ts` ได้เลย ชื่อ template มีดังนี้:

| Framework | TypeScript | JavaScript |
|---|---|---|
| React | `react-ts` | `react` |
| React + React Compiler | `react-compiler-ts` | `react-compiler` |
| Vue | `vue-ts` | `vue` |
| Svelte | `svelte-ts` | `svelte` |
| Solid | `solid-ts` | `solid` |
| Preact | `preact-ts` | `preact` |
| Lit | `lit-ts` | `lit` |
| Qwik | `qwik-ts` | `qwik` |
| ไม่ใช้ framework | `vanilla-ts` | `vanilla` |

คำสั่งของเครื่องมือเว็บอยู่ใน `src-oxy/oxy.json`:

[code]

ที่อยู่ไฟล์นับจาก `src-oxy/` ส่วนคำสั่งรันใน `src-webview/` ทีนี้ `oxy dev` จะเปิด Vite แล้วแสดงหน้าเว็บให้ พอคุณบันทึกไฟล์ หน้าก็เปลี่ยนตาม ส่วน `oxy build` จะรันคำสั่งใน `build` แล้วแพ็กโฟลเดอร์ที่ระบุไว้ใน `page`

ถ้าใช้เครื่องมืออื่น ก็วางไฟล์ไว้ใน `src-webview/` แล้วแก้คำสั่งพวกนี้

## ใส่ Oxy เข้าไปในเว็บที่มีอยู่แล้ว

ในโฟลเดอร์ของเว็บที่ทำไว้แล้ว รัน `oxy init` แล้วจะได้โฟลเดอร์ `src-oxy/` เพิ่มมาอันเดียว ไฟล์อื่นไม่ถูกแก้เลย

[code]

คำสั่งนี้อ่าน `package.json` เพื่อหาว่าใช้เครื่องมือเว็บตัวไหน มีคำสั่งอะไร และใช้ package manager ตัวไหน แล้วเขียนลง `src-oxy/oxy.json` ให้ รู้จัก Vite, SvelteKit, Next.js, Nuxt, Astro, Angular, Create React App และ Vue CLI ลองดูสิ่งที่คำสั่งพิมพ์ออกมาด้วย เพราะ project ของคุณอาจใช้พอร์ตหรือโฟลเดอร์อื่น

จากนั้นหน้าเว็บจะมี `oxy` ให้ใช้ ตามที่อธิบายไว้ใน[แสดงหน้าเว็บ](webview.md) แต่ถ้าเปิดในเบราว์เซอร์ทั่วไปจะไม่มี `oxy` ถ้าเว็บต้องใช้ได้ทั้งสองที่ ให้เช็กก่อนด้วย `if (window.oxy)`

แอปไม่มีเว็บเซิร์ฟเวอร์ เครื่องมือที่สร้างเซิร์ฟเวอร์มาด้วย เช่น Next.js หรือ SvelteKit จึงต้องตั้งให้เขียนหน้าเว็บออกมาเป็นไฟล์

## Type จาก Blood

`types` คือชื่อไฟล์ที่ `oxy` จะเขียน type ของ TypeScript ลงไป ทั้งของ state และ message โค้ด Blood นี้

[code]

จะได้ type แบบนี้:

[code]

จากนั้น editor จะรู้จักทุก field และทุก message ถ้าให้ `build` รัน `tsc` ก่อน เวลาส่ง message ผิด build ก็จะหยุด:

[code]

## ใช้ state ใน React

[code]

แอปใหม่มีโค้ดนี้อยู่แล้วใน `src/App.tsx` ส่วน framework อื่นก็มีแบบเดียวกันในวิธีของตัวเอง ใน component ให้เรียก `useOxyState()` และส่ง message ด้วย `oxy.send({ Toggle: task.id })` แอปเต็ม ๆ พร้อม test อยู่ที่ [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react)
