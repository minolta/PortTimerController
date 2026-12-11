#include <Arduino.h>
#include <unity.h>
#include <PortTimerController.h>

PortTimerController ctrl;

void setUp(void) {
  ctrl.begin(HIGH);
}

void tearDown(void) {
  ctrl.setPort("D1", LOW, 0.0f);
  ctrl.setPort("D2", LOW, 0.0f);
  ctrl.setPort("D5", LOW, 0.0f);
  ctrl.setPort("D6", LOW, 0.0f);
  ctrl.setPort("D7", LOW, 0.0f);
  ctrl.setPort("D8", LOW, 0.0f);
}

void test_keep_longer_remaining_time(void) {
  TEST_ASSERT_TRUE(ctrl.setPort("D1", HIGH, 3.0f));

  unsigned long start = millis();
  while (millis() - start < 400) {
    ctrl.update();
    yield();
  }

  unsigned long beforeRem = ctrl.getRemainingMs("D1");
  TEST_ASSERT_TRUE(ctrl.setPort("D1", HIGH, 1.0f));
  unsigned long afterRem = ctrl.getRemainingMs("D1");

  TEST_ASSERT_TRUE(afterRem <= beforeRem);
  TEST_ASSERT_TRUE(afterRem > 1500);
}

void test_extend_when_new_duration_is_longer(void) {
  TEST_ASSERT_TRUE(ctrl.setPort("D2", HIGH, 1.0f));

  unsigned long start = millis();
  while (millis() - start < 200) {
    ctrl.update();
    yield();
  }

  TEST_ASSERT_TRUE(ctrl.setPort("D2", HIGH, 2.5f));
  TEST_ASSERT_TRUE(ctrl.getRemainingMs("D2") > 2000);
}

void setup() {
  delay(2000);
  UNITY_BEGIN();
  RUN_TEST(test_keep_longer_remaining_time);
  RUN_TEST(test_extend_when_new_duration_is_longer);
  UNITY_END();
}

void loop() {
}