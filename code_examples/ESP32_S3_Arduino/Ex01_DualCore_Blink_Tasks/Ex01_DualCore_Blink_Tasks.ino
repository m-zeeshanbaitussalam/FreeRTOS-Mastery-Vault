/**
 * Ex01_DualCore_Blink_Tasks.ino (Subtopics 1.1 & 1.2)
 * Demonstrates preemptive multi-tasking pinned to ESP32-S3 Core 0 and Core 1.
 * Note: ESP32-S3 GPIO 6 & 7 match your hardware LED test rig.
 */
#include <Arduino.h>

static constexpr uint8_t PIN_LED_A = 6;
static constexpr uint8_t PIN_LED_B = 7;

static void taskBlinkFast(void *pvParams) {
  (void)pvParams;
  pinMode(PIN_LED_A, OUTPUT);
  for (;;) {
    digitalWrite(PIN_LED_A, !digitalRead(PIN_LED_A));
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

static void taskBlinkSlow(void *pvParams) {
  (void)pvParams;
  pinMode(PIN_LED_B, OUTPUT);
  for (;;) {
    digitalWrite(PIN_LED_B, !digitalRead(PIN_LED_B));
    Serial.printf("[Core %d] Slow LED toggled @ tick %lu\n",
                  xPortGetCoreID(), (unsigned long)xTaskGetTickCount());
    vTaskDelay(pdMS_TO_TICKS(750));
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  /* Notice: On ESP32-S3 FreeRTOS, stack depth is in BYTES (4096B = safe for Serial.printf) */
  xTaskCreatePinnedToCore(taskBlinkFast, "FastLED", 2048, nullptr, 3, nullptr, 1);
  xTaskCreatePinnedToCore(taskBlinkSlow, "SlowLED", 4096, nullptr, 2, nullptr, 0);
  /* Delete Arduino loopTask so it consumes 0 RAM/CPU */
  vTaskDelete(nullptr);
}

void loop() {}
