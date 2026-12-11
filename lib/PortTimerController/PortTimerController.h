#ifndef PORT_TIMER_CONTROLLER_H
#define PORT_TIMER_CONTROLLER_H

#include <Arduino.h>

#ifndef D1
  #define D1 5
#endif
#ifndef D2
  #define D2 4
#endif
#ifndef D5
  #define D5 14
#endif
#ifndef D6
  #define D6 12
#endif
#ifndef D7
  #define D7 13
#endif
#ifndef D8
  #define D8 15
#endif

class PortTimerController {
private:
  struct PortSlot {
    const char* name;
    uint8_t pin;
    uint8_t initLogic;       // ค่าเริ่มต้นของพอร์ต (HIGH หรือ LOW)
    float initDurationSec;   // ระยะเวลาเริ่มต้น (วินาที); 0.0f = ค้างค่า initLogic แบบไม่จับเวลา
    uint8_t inactiveLogic;   // สถานะเมื่อหมดเวลาจับเวลา
    bool isTimed;
    unsigned long endTime;
  };

  static const size_t PORT_COUNT = 6;
  PortSlot ports[PORT_COUNT];

  bool equalsIgnoreCase(const char* a, const char* b) const;
  int findPortIndex(const char* portName) const;
  void applyInitToSlot(size_t idx, unsigned long now);

public:
  PortTimerController();

  // กำหนดค่าเริ่มต้นรายพอร์ต (เรียกก่อนหรือหลัง begin() ก็ได้)
  bool setInitValue(const char* portName, uint8_t logic, float durationSec = 0.0f);

  // ตั้งค่าเริ่มต้นให้ทุกพอร์ตพร้อมกัน
  void setAllInitValue(uint8_t logic, float durationSec = 0.0f);

  // เริ่มต้นพอร์ตทั้งหมดและจ่ายค่า init value ออกขา I/O
  // defaultInactiveLogic: สถานะเมื่อหมดเวลา (ค่าเริ่มต้น LOW)
  void begin(uint8_t defaultInactiveLogic = LOW);

  // รีเซ็ตพอร์ตกลับไปใช้ค่า init value ที่ตั้งไว้
  bool resetPort(const char* portName);
  void resetAllPorts();

  bool setPort(const char* portName, uint8_t logic, float durationSec = 0.0f);
  void update();
  bool isRunning(const char* portName) const;
  unsigned long getRemainingMs(const char* portName) const;
};

#endif