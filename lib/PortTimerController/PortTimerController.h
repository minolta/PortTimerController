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

class PortTimerController
{
private:
    struct PortSlot
    {
        const char *name;
        uint8_t pin;
        uint8_t initLogic;
        float initDurationSec;
        uint8_t inactiveLogic;
        bool isTimed;
        unsigned long endTime;
    };

    static const size_t PORT_COUNT = 6;
    PortSlot ports[PORT_COUNT];

    bool equalsIgnoreCase(const char *a, const char *b) const;
    int findPortIndex(const char *portName) const;
    void applyInitToSlot(size_t idx, unsigned long now);
    void appendPortJson(String &out, size_t idx, unsigned long now, bool includeComma) const;

public:
    PortTimerController();

    bool setInitValue(const char *portName, uint8_t logic, float durationSec = 0.0f);
    void setAllInitValue(uint8_t logic, float durationSec = 0.0f);
    void begin(uint8_t defaultInactiveLogic = LOW);

    bool resetPort(const char *portName);
    void resetAllPorts();

    bool setPort(const char *portName, uint8_t logic, float durationSec = 0.0f);
    void update();
    bool isRunning(const char *portName) const;
    unsigned long getRemainingMs(const char *portName) const;

    // คืนสถานะของพอร์ตเดียวในรูปแบบ JSON string (ถ้าไม่พบพอร์ตคืนค่า "{}")
    String getPortStatusJson(const char *portName) const;

    // คืนสถานะของพอร์ตทั้งหมด (D1, D2, D5, D6, D7, D8) ในรูปแบบ JSON string
    String getAllPortStatusJson() const;
};

#endif