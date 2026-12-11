#include <Arduino.h>
#include <unity.h>
#include <PortTimerController.h>

PortTimerController ctrl;

void setUp(void) {
  ctrl.setAllInitValue(LOW, 0.0f);
  ctrl.begin(LOW);
}

void tearDown(void) {
  ctrl.setAllInitValue(LOW, 0.0f);
  ctrl.resetAllPorts();
}

void test_do_not_decrease_remaining_time(void) {
  TEST_ASSERT_TRUE(ctrl.setPort("D1", HIGH, 3.0f));

  unsigned long start = millis();
  while (millis() - start < 500) {
    ctrl.update();
    yield();
  }

  unsigned long beforeRem = ctrl.getRemainingMs("D1");
  TEST_ASSERT_TRUE(ctrl.setPort("D1", HIGH, 1.0f));
  unsigned long afterRem = ctrl.getRemainingMs("D1");

  TEST_ASSERT_TRUE(afterRem <= beforeRem);
  TEST_ASSERT_TRUE(afterRem > 1500);
}

void test_increase_remaining_time_when_longer(void) {
  TEST_ASSERT_TRUE(ctrl.setPort("D2", HIGH, 1.0f));

  unsigned long start = millis();
  while (millis() - start < 200) {
    ctrl.update();
    yield();
  }

  TEST_ASSERT_TRUE(ctrl.setPort("D2", HIGH, 2.5f));
  TEST_ASSERT_TRUE(ctrl.getRemainingMs("D2") > 2000);
}

void test_init_value_and_reset(void) {
  PortTimerController customCtrl;
  customCtrl.setInitValue("D1", HIGH, 0.0f);
  customCtrl.setInitValue("D2", HIGH, 0.5f);
  customCtrl.begin(LOW);

  TEST_ASSERT_EQUAL_UINT8(HIGH, digitalRead(D1));
  TEST_ASSERT_EQUAL_UINT8(HIGH, digitalRead(D2));
  TEST_ASSERT_TRUE(customCtrl.isRunning("D2"));

  unsigned long start = millis();
  while (millis() - start < 700) {
    customCtrl.update();
    yield();
  }

  TEST_ASSERT_EQUAL_UINT8(HIGH, digitalRead(D1));
  TEST_ASSERT_EQUAL_UINT8(LOW, digitalRead(D2));
  TEST_ASSERT_FALSE(customCtrl.isRunning("D2"));

  customCtrl.setPort("D1", LOW, 0.0f);
  TEST_ASSERT_EQUAL_UINT8(LOW, digitalRead(D1));
  TEST_ASSERT_TRUE(customCtrl.resetPort("D1"));
  TEST_ASSERT_EQUAL_UINT8(HIGH, digitalRead(D1));
}

void test_get_all_port_status_json(void) {
  ctrl.setPort("D1", HIGH, 2.0f);
  String json = ctrl.getAllPortStatusJson();

  TEST_ASSERT_TRUE(json.indexOf("\"ports\":[") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"port\":\"D1\"") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"port\":\"D2\"") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"port\":\"D5\"") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"port\":\"D6\"") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"port\":\"D7\"") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"port\":\"D8\"") >= 0);
  TEST_ASSERT_TRUE(json.indexOf("\"is_timed\":true") >= 0);

  String singleJson = ctrl.getPortStatusJson("D1");
  TEST_ASSERT_TRUE(singleJson.indexOf("\"port\":\"D1\"") >= 0);
  TEST_ASSERT_EQUAL_STRING("{}", ctrl.getPortStatusJson("INVALID").c_str());
}

void setup() {
  delay(2000);
  UNITY_BEGIN();
  RUN_TEST(test_do_not_decrease_remaining_time);
  RUN_TEST(test_increase_remaining_time_when_longer);
  RUN_TEST(test_init_value_and_reset);
  RUN_TEST(test_get_all_port_status_json);
  UNITY_END();
}

void loop() {
}