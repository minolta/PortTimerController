# PortTimerController (ESP8266 Library)

ไลบรารีควบคุมพอร์ต Output (`D1`, `D2`, `D5`, `D6`, `D7`, `D8`) บนบอร์ด **ESP8266** แบบ non-blocking ด้วย `millis()` รองรับการกำหนดค่าเริ่มต้น (`init value`) รับเวลาเป็นหน่วยวินาที (รองรับทศนิยม) และใช้กติกา **"ไม่ลดเวลาที่เหลืออยู่เดิม หากเวลาที่ส่งมาใหม่น้อยกว่า"**

---

## คุณสมบัติหลัก

* **รองรับพอร์ตมาตรฐาน ESP8266:** `D1` (GPIO5), `D2` (GPIO4), `D5` (GPIO14), `D6` (GPIO12), `D7` (GPIO13) และ `D8` (GPIO15) โดยสามารถส่งชื่อพอร์ตแบบไม่คำนึงถึงตัวพิมพ์เล็ก-ใหญ่ (เช่น `"d1"` หรือ `"D1"`)
* **จับเวลาแบบ Non-blocking (`millis()`):** ไม่บล็อกการทำงานของ `loop()` และคำนวณส่วนต่างเวลาแบบ signed (`long`) เพื่อรองรับการวนรอบ (overflow) ของ `millis()`
* **ป้องกันการลดเวลาโดยไม่ตั้งใจ:** เมื่อเรียก `setPort()` ซ้ำบนพอร์ตที่กำลังนับเวลาอยู่ หาก `durationSec` ที่ส่งเข้ามาใหม่น้อยกว่าเวลาที่เหลืออยู่จริง ระบบจะคงเวลาสิ้นสุดเดิมไว้ แต่หากมากกว่าจะขยายเวลาให้อัตโนมัติ
* **กำหนดค่าเริ่มต้น (`init value`) ได้ยืดหยุ่น:** สามารถตั้งค่า logic เริ่มต้น (`HIGH`/`LOW`) และระยะเวลาเปิดเริ่มต้น (วินาที) แยกตามรายพอร์ตหรือทั้งระบบ พร้อมคำสั่งรีเซ็ตกลับไปใช้ค่าเริ่มต้นได้ทุกเมื่อ
* **พร้อมใช้งานกับ PlatformIO:** จัดโครงสร้างแยกส่วนไลบรารี (`lib/PortTimerController/`) พร้อม `library.json` และชุดทดสอบ Unity (`test/`) รองรับตั้งแต่ PlatformIO Core `3.3.4` ขึ้นไป

---

## โครงสร้างโปรเจกต์

```text
PortTimerController_Lib/
├── platformio.ini
├── library.json
├── README.md
├── lib/
│   └── PortTimerController/
│       ├── library.json
│       ├── PortTimerController.h
│       └── PortTimerController.cpp
├── src/
│   └── main.cpp
└── test/
    └── test_port_timer.cpp
```

---

## การติดตั้งและนำไปใช้งาน

### 1. นำไปใช้ในโปรเจกต์ PlatformIO อื่น
คัดลอกโฟลเดอร์ `lib/PortTimerController` ไปวางไว้ในโฟลเดอร์ `lib/` ของโปรเจกต์ ESP8266 ปลายทาง จากนั้นเรียกใช้งานผ่าน `#include <PortTimerController.h>`

### 2. การตั้งค่า `platformio.ini`
```ini
[env:nodemcuv2]
platform = espressif8266
board = nodemcuv2
framework = arduino
monitor_speed = 115200
```

---

## ตัวอย่างการใช้งาน

```cpp
#include <Arduino.h>
#include <PortTimerController.h>

PortTimerController io;

void setup() {
  Serial.begin(115200);

  // 1. กำหนดค่าเริ่มต้นรายพอร์ต (เรียกก่อนหรือหลัง begin() ได้)
  io.setInitValue("D1", HIGH, 0.0f); // D1 เริ่มเป็น HIGH แบบค้างสถานะไว้ (ไม่จับเวลา)
  io.setInitValue("D2", HIGH, 2.5f); // D2 เริ่มเป็น HIGH นาน 2.5 วินาที แล้วกลับเป็น LOW

  // 2. เริ่มต้นพอร์ตทั้งหมด และกำหนดสถานะเมื่อหมดเวลาเป็น LOW
  io.begin(LOW);

  // 3. สั่งเปิดพอร์ต D5 เป็น HIGH นาน 5.0 วินาที
  io.setPort("D5", HIGH, 5.0f);

  // ตัวอย่างกติกาไม่ลดเวลา:
  // หากผ่านไป 1 วินาที (D5 เหลือ 4.0 วินาที) แล้วเรียก io.setPort("D5", HIGH, 2.0f)
  // ระบบจะยังคงนับถอยหลัง 4.0 วินาทีเดิมไว้ ไม่ลดเหลือ 2.0 วินาที
}

void loop() {
  // ต้องเรียก update() ต่อเนื่องใน loop() เพื่อให้ระบบตรวจสอบเวลาและคืนค่าพอร์ตเมื่อครบกำหนด
  io.update();
}
```

---

## อ้างอิง API (Public Methods)

| เมธอด | พารามิเตอร์ | คำอธิบาย |
| :--- | :--- | :--- |
| `setInitValue` | `(const char* portName, uint8_t logic, float durationSec = 0.0f)` | กำหนดค่า logic เริ่มต้นและเวลาเริ่มต้น (วินาที) ของพอร์ตที่ระบุ (`durationSec = 0` คือไม่จับเวลา) |
| `setAllInitValue` | `(uint8_t logic, float durationSec = 0.0f)` | กำหนดค่าเริ่มต้นเหมือนกันให้ทุกพอร์ต (`D1`–`D8`) |
| `begin` | `(uint8_t defaultInactiveLogic = LOW)` | ตั้งค่าพอร์ตทั้งหมดเป็น `OUTPUT` จ่ายค่า `init value` เริ่มต้น และกำหนดสถานะเมื่อหมดเวลา |
| `setPort` | `(const char* portName, uint8_t logic, float durationSec = 0.0f)` | ตั้งค่า `logic` และระยะเวลาเปิด (วินาที); หากพอร์ตกำลังจับเวลาอยู่และเวลาใหม่น้อยกว่าเวลาที่เหลือจะไม่ลดเวลา |
| `resetPort` | `(const char* portName)` | คืนค่าพอร์ตที่ระบุกลับไปใช้ `init value` ที่ตั้งไว้ |
| `resetAllPorts` | `()` | คืนค่าทุกพอร์ตกลับไปใช้ `init value` ที่ตั้งไว้ |
| `update` | `()` | อัปเดตตัวจับเวลาเทียบกับ `millis()` และปรับพอร์ตกลับเป็น `inactiveLogic` เมื่อครบกำหนด |
| `isRunning` | `(const char* portName)` | คืนค่า `true` หากพอร์ตนั้นกำลังอยู่ในสถานะจับเวลา |
| `getRemainingMs` | `(const char* portName)` | คืนค่าเวลาที่เหลืออยู่ก่อนครบกำหนด (หน่วยมิลลิวินาที) |

---

## การรันชุดทดสอบ (Unit Test) บน PlatformIO

โปรเจกต์มีไฟล์ทดสอบในโฟลเดอร์ `test/test_port_timer.cpp` สำหรับตรวจสอบการทำงานของตัวจับเวลา กติกาการไม่ลดเวลา และการตั้งค่าเริ่มต้น:

```bash
# รันชุดทดสอบบนบอร์ด ESP8266
pio test -e nodemcuv2 -v

# คอมไพล์โปรเจกต์หลัก
pio run -e nodemcuv2
```

---

## ข้อควรระวังในการใช้งาน

* **ขา `D8` (GPIO15) บน ESP8266:** ขา `D8` เป็น Strapping Pin ที่ต้องมีสถานะ `LOW` ขณะบูตระบบ ควรหลีกเลี่ยงการตั้ง `init value` ของ `D8` เป็น `HIGH` หากต่ออยู่กับวงจรภายนอกที่อาจดึงระดับแรงดันค้างไว้ตอนรีสตาร์ทหรืออัปโหลดเฟิร์มแวร์
* **การใช้งานกับ PlatformIO 3.3.4:** ให้คงรูปแบบไฟล์ `platformio.ini` แบบพื้นฐานโดยไม่ใส่คีย์ของ PlatformIO รุ่นใหม่ (4.x–6.x) และวางไลบรารีไว้ใน `lib/PortTimerController/` เพื่อให้ระบบค้นหา dependency ได้ถูกต้อง