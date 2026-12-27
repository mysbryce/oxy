# ติดตั้ง Oxy

Oxy มีคำสั่งเดียวคือ `oxy` กับแพ็กเกจ Blood อีกไม่กี่ตัวที่แอปจะดาวน์โหลดเอง ก่อนเริ่ม เครื่องของคุณต้องมี Blood และคอมไพเลอร์ภาษา C

> [!WARNING]
> Blood ยังอยู่ในช่วง pre-alpha และเปลี่ยนบ่อย Oxy ใช้กับเวอร์ชัน 0.0.25 ต้องลงเวอร์ชันนี้ให้ตรง

## สิ่งที่ต้องมี

::: windows
- Windows 10 หรือ 11 แบบ 64 บิต
- Blood 0.0.25 ติดตั้งตามหน้า [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md)
- Clang 16 ขึ้นไป และ Visual Studio Build Tools ที่ลงชุด C++ กับ Windows SDK ไว้

ส่วน WebView2 ที่แอป webview ใช้ มีมากับ Windows แล้ว
:::
::: linux
- Ubuntu 24.04 หรือระบบที่ใกล้เคียง
- Blood 0.0.25 ติดตั้งตาม [README ของ Blood](https://github.com/anomalyco/blood#readme)
- Clang และไฟล์สำหรับพัฒนาของ webview:

[code]

ถ้าทำแอป native ต้องลงแพ็กเกจอีกชุด กับ [wgpu-native](https://github.com/gfx-rs/wgpu-native) เวอร์ชัน 29 ซึ่งเป็นตัววาดหน้าจอด้วย Vulkan ให้เอาแค่ไฟล์ `.a` ตามคำสั่งข้างล่าง มันจะรวมเข้าไปในแอป คนที่ใช้แอปก็ไม่ต้องลงเองอีก

[code]

ส่วน Fedora ยังใช้ไม่ได้
:::
::: macos
Oxy ยังใช้บน macOS ไม่ได้ แต่อยู่ในแผน โดยจะใช้ WKWebView กับหน้าเว็บ และใช้ Metal กับแอป native
:::

## ติดตั้งคำสั่ง oxy

ดาวน์โหลด `oxy` จาก [release ล่าสุด](https://github.com/mysbryce/oxy/releases/latest) แล้ววางไว้ข้าง `blood` เพราะโฟลเดอร์นั้นอยู่ใน `PATH` อยู่แล้ว:

::: windows
[code]
:::
::: linux
[code]
:::

หรือจะ build จากซอร์สโค้ดเองก็ได้ ถ้าใช้ Linux ให้ตัด `.exe` ออก

[code]

## ลองว่าใช้ได้

`oxy doctor` จะตรวจของในรายการด้านบนให้ทั้งหมด แล้วบอกว่าส่วนที่ขาดต้องติดตั้งยังไง

[code]

จะมีหน้าต่างเล็ก ๆ ที่มีตัวนับเปิดขึ้นมา รอบแรกจะช้าหน่อย เพราะ Blood ต้อง build ทุกอย่างก่อนหนึ่งครั้ง

## ถ้าใช้ไม่ได้

| ข้อความที่เจอ | วิธีแก้ |
|---|---|
| `refused external package "ui"` | Visual Studio อยู่นอก `Program Files` ให้เปิดจาก Developer PowerShell ของ Visual Studio |
| `There is no package.blood here` | เข้าไปที่โฟลเดอร์ของแอปก่อน |
| แอปถามหา `libwebkitgtk` | ติดตั้งแพ็กเกจตามรายการด้านบน |
| Blood หยุดเพราะ error เรื่อง `clang`, linker หรือ header | รัน `oxy doctor` จะบอกให้ว่าขาดอะไร |
