#include <Arduino.h>

#include <PortTimerController.h>

PortTimerController timerCtrl;

void setup() {
  Serial.begin(115200);
  timerCtrl.begin(HIGH);

  // เปิด D1 เป็น HIGH นาน 4.5 วินาที
  timerCtrl.setPort("D1", HIGH, 4.5f);
}

void loop() {
  timerCtrl.update();
}