#include "PortTimerController.h"

PortTimerController::PortTimerController()
{
    ports[0] = {"D1", D1, LOW, 0.0f, LOW, false, 0};
    ports[1] = {"D2", D2, LOW, 0.0f, LOW, false, 0};
    ports[2] = {"D5", D5, LOW, 0.0f, LOW, false, 0};
    ports[3] = {"D6", D6, LOW, 0.0f, LOW, false, 0};
    ports[4] = {"D7", D7, LOW, 0.0f, LOW, false, 0};
    ports[5] = {"D8", D8, LOW, 0.0f, LOW, false, 0};
}

bool PortTimerController::equalsIgnoreCase(const char *a, const char *b) const
{
    if (!a || !b)
        return false;
    while (*a && *b)
    {
        char ca = (*a >= 'A' && *a <= 'Z') ? (*a + ('a' - 'A')) : *a;
        char cb = (*b >= 'A' && *b <= 'Z') ? (*b + ('a' - 'A')) : *b;
        if (ca != cb)
            return false;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int PortTimerController::findPortIndex(const char *portName) const
{
    for (size_t i = 0; i < PORT_COUNT; i++)
    {
        if (equalsIgnoreCase(ports[i].name, portName))
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void PortTimerController::applyInitToSlot(size_t idx, unsigned long now)
{
    pinMode(ports[idx].pin, OUTPUT);
    digitalWrite(ports[idx].pin, ports[idx].initLogic ? HIGH : LOW);

    unsigned long durMs = (ports[idx].initDurationSec > 0.0f)
                              ? static_cast<unsigned long>(ports[idx].initDurationSec * 1000.0f)
                              : 0UL;

    if (durMs > 0)
    {
        ports[idx].isTimed = true;
        ports[idx].endTime = now + durMs;
    }
    else
    {
        ports[idx].isTimed = false;
        ports[idx].endTime = 0;
    }
}

void PortTimerController::appendPortJson(String &out, size_t idx, unsigned long now, bool includeComma) const
{
    const PortSlot &p = ports[idx];
    uint8_t currentPinState = digitalRead(p.pin) ? HIGH : LOW;
    unsigned long remainingMs = 0UL;

    if (p.isTimed)
    {
        long diff = static_cast<long>(p.endTime - now);
        remainingMs = (diff > 0) ? static_cast<unsigned long>(diff) : 0UL;
    }

    float remainingSec = static_cast<float>(remainingMs) / 1000.0f;

    out += "{";
    out += "\"port\":\"";
    out += p.name;
    out += "\",";
    out += "\"pin\":";
    out += String(p.pin);
    out += ",";
    out += "\"logic\":\"";
    out += (currentPinState == HIGH ? "HIGH" : "LOW");
    out += "\",";
    out += "\"logic_val\":";
    out += String(currentPinState);
    out += ",";
    out += "\"init_logic\":\"";
    out += (p.initLogic == HIGH ? "HIGH" : "LOW");
    out += "\",";
    out += "\"init_duration_sec\":";
    out += String(p.initDurationSec, 2);
    out += ",";
    out += "\"is_timed\":";
    out += (p.isTimed ? "true" : "false");
    out += ",";
    out += "\"remaining_ms\":";
    out += String(remainingMs);
    out += ",";
    out += "\"remaining_sec\":";
    out += String(remainingSec, 3);
    out += "}";
    if (includeComma)
    {
        out += ",";
    }
}

bool PortTimerController::setInitValue(const char *portName, uint8_t logic, float durationSec)
{
    int idx = findPortIndex(portName);
    if (idx < 0 || durationSec < 0.0f)
    {
        return false;
    }
    ports[idx].initLogic = logic ? HIGH : LOW;
    ports[idx].initDurationSec = durationSec;
    return true;
}

void PortTimerController::setAllInitValue(uint8_t logic, float durationSec)
{
    if (durationSec < 0.0f)
        return;
    uint8_t normalized = logic ? HIGH : LOW;
    for (size_t i = 0; i < PORT_COUNT; i++)
    {
        ports[i].initLogic = normalized;
        ports[i].initDurationSec = durationSec;
    }
}

void PortTimerController::begin(uint8_t defaultInactiveLogic)
{
    unsigned long now = millis();
    uint8_t inactive = defaultInactiveLogic ? HIGH : LOW;
    for (size_t i = 0; i < PORT_COUNT; i++)
    {
        ports[i].inactiveLogic = inactive;
        applyInitToSlot(i, now);
    }
}

bool PortTimerController::resetPort(const char *portName)
{
    int idx = findPortIndex(portName);
    if (idx < 0)
        return false;
    applyInitToSlot(static_cast<size_t>(idx), millis());
    return true;
}

void PortTimerController::resetAllPorts()
{
    unsigned long now = millis();
    for (size_t i = 0; i < PORT_COUNT; i++)
    {
        applyInitToSlot(i, now);
    }
}

bool PortTimerController::setPort(const char *portName, uint8_t logic, float durationSec)
{
    int idx = findPortIndex(portName);
    if (idx < 0 || durationSec < 0.0f)
    {
        return false;
    }

    unsigned long durationMs = static_cast<unsigned long>(durationSec * 1000.0f);
    unsigned long now = millis();

    if (durationMs > 0 && ports[idx].isTimed)
    {
        long remainingSigned = static_cast<long>(ports[idx].endTime - now);
        unsigned long remainingMs = (remainingSigned > 0) ? static_cast<unsigned long>(remainingSigned) : 0UL;

        // ถ้าเวลาใหม่น้อยกว่าเวลาที่เหลืออยู่เดิม -> ไม่ต้องเปลี่ยนเวลา
        if (durationMs < remainingMs)
        {
            digitalWrite(ports[idx].pin, logic ? HIGH : LOW);
            return true;
        }
    }

    digitalWrite(ports[idx].pin, logic ? HIGH : LOW);

    if (durationMs > 0)
    {
        ports[idx].isTimed = true;
        ports[idx].endTime = now + durationMs;
    }
    else
    {
        ports[idx].isTimed = false;
        ports[idx].endTime = 0;
    }

    return true;
}

void PortTimerController::update()
{
    unsigned long now = millis();
    for (size_t i = 0; i < PORT_COUNT; i++)
    {
        if (ports[i].isTimed)
        {
            if (static_cast<long>(now - ports[i].endTime) >= 0)
            {
                digitalWrite(ports[i].pin, ports[i].inactiveLogic);
                ports[i].isTimed = false;
                ports[i].endTime = 0;
            }
        }
    }
}

bool PortTimerController::isRunning(const char *portName) const
{
    int idx = findPortIndex(portName);
    if (idx < 0)
        return false;
    return ports[idx].isTimed;
}

unsigned long PortTimerController::getRemainingMs(const char *portName) const
{
    int idx = findPortIndex(portName);
    if (idx < 0 || !ports[idx].isTimed)
        return 0UL;
    unsigned long now = millis();
    long diff = static_cast<long>(ports[idx].endTime - now);
    return (diff > 0) ? static_cast<unsigned long>(diff) : 0UL;
}

String PortTimerController::getPortStatusJson(const char *portName) const
{
    int idx = findPortIndex(portName);
    if (idx < 0)
        return "{}";
    String out;
    out.reserve(220);
    appendPortJson(out, static_cast<size_t>(idx), millis(), false);
    return out;
}

String PortTimerController::getAllPortStatusJson() const
{
    unsigned long now = millis();
    String out;
    out.reserve(1400);
    out += "{\"millis\":";
    out += String(now);
    out += ",\"ports\":[";
    for (size_t i = 0; i < PORT_COUNT; i++)
    {
        appendPortJson(out, i, now, (i + 1 < PORT_COUNT));
    }
    out += "]}";
    return out;
}