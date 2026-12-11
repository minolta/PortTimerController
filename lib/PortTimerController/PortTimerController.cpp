
#include "PortTimerController.h"

PortTimerController::PortTimerController() {
  ports[0] = { "D1", D1, HIGH, LOW, false, 0 };
  ports[1] = { "D2", D2, HIGH, LOW, false, 0 };
  ports[2] = { "D5", D5, HIGH, LOW, false, 0 };
  ports[3] = { "D6", D6, HIGH, LOW, false, 0 };
  ports[4] = { "D7", D7, HIGH, LOW, false, 0 };
  ports[5] = { "D8", D8, HIGH, LOW, false, 0 };
}

bool PortTimerController::equalsIgnoreCase(const char* a, const char* b) const {
  if (!a || !b) return false;
  while (*a && *b) {
    char ca = (*a >= 'A' && *a <= 'Z') ? (*a + ('a' - 'A')) : *a;
    char cb = (*b >= 'A' && *b <= 'Z') ? (*b + ('a' - 'A')) : *b;
    if (ca != cb) return false;
    a++;
    b++;
  }
  return *a == '\0' && *b == '\0';
}

int PortTimerController::findPortIndex(const char* portName) const {
  for (size_t i = 0; i < PORT_COUNT; i++) {
    if (equalsIgnoreCase(ports[i].name, portName)) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

void PortTimerController::begin(uint8_t defaultActiveLogic) {
  uint8_t defaultInactive = (defaultActiveLogic == HIGH) ? LOW : HIGH;
  for (size_t i = 0; i < PORT_COUNT; i++) {
    ports[i].activeLogic = defaultActiveLogic;
    ports[i].inactiveLogic = defaultInactive;
    ports[i].isTimed = false;
    ports[i].endTime = 0;

    pinMode(ports[i].pin, OUTPUT);
    digitalWrite(ports[i].pin, defaultInactive);
  }
}

bool PortTimerController::setPort(const char* portName, uint8_t logic, float durationSec) {
  int idx = findPortIndex(portName);
  if (idx < 0 || durationSec < 0.0f) {
    return false;
  }

  unsigned long durationMs = static_cast<unsigned long>(durationSec * 1000.0f);
  unsigned long now = millis();

  if (durationMs > 0 && ports[idx].isTimed) {
    long remainingSigned = static_cast<long>(ports[idx].endTime - now);
    unsigned long remainingMs = (remainingSigned > 0) ? static_cast<unsigned long>(remainingSigned) : 0UL;

    // ถ้าเวลาใหม่น้อยกว่าเวลาที่เหลืออยู่เดิม -> ไม่ต้องเปลี่ยนเวลา
    if (durationMs < remainingMs) {
      digitalWrite(ports[idx].pin, logic ? HIGH : LOW);
      return true;
    }
  }

  digitalWrite(ports[idx].pin, logic ? HIGH : LOW);

  if (durationMs > 0) {
    ports[idx].isTimed = true;
    ports[idx].endTime = now + durationMs;
  } else {
    ports[idx].isTimed = false;
    ports[idx].endTime = 0;
  }

  return true;
}

void PortTimerController::update() {
  unsigned long now = millis();
  for (size_t i = 0; i < PORT_COUNT; i++) {
    if (ports[i].isTimed) {
      if (static_cast<long>(now - ports[i].endTime) >= 0) {
        digitalWrite(ports[i].pin, ports[i].inactiveLogic);
        ports[i].isTimed = false;
        ports[i].endTime = 0;
      }
    }
  }
}

bool PortTimerController::isRunning(const char* portName) const {
  int idx = findPortIndex(portName);
  if (idx < 0) return false;
  return ports[idx].isTimed;
}

unsigned long PortTimerController::getRemainingMs(const char* portName) const {
  int idx = findPortIndex(portName);
  if (idx < 0 || !ports[idx].isTimed) return 0UL;
  unsigned long now = millis();
  long diff = static_cast<long>(ports[idx].endTime - now);
  return (diff > 0) ? static_cast<unsigned long>(diff) : 0UL;
}