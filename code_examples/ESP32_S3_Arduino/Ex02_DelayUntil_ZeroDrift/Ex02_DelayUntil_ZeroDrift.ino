/**
 * Ex02_DelayUntil_ZeroDrift.ino (Subtopic 1.3)
 * Compares cumulative drift of vTaskDelay() vs exact periodic xTaskDelayUntil().
 */
#include <Arduino.h>

static void taskDrifty(void *pv) {
  (void)pv;
  for (int i = 0; i < 5; i++) {
    uint64_t t0 = esp_timer_get_time();
    delayMicroseconds(12000); /* Simulated 12 ms variable workload */
    Serial.printf("[vTaskDelay]      t = %llu ms\n", (unsigned long long)(t0 / 1000ULL));
    vTaskDelay(pdMS_TO_TICKS(100)); /* Actual period becomes ~112 ms! */
  }
  vTaskDelete(nullptr);
}

static void taskDeterministic(void *pv) {
  (void)pv;
  const TickType_t xPeriod = pdMS_TO_TICKS(100);
  TickType_t xLastWake = xTaskGetTickCount();
  for (;;) {
    uint64_t t0 = esp_timer_get_time();
    delayMicroseconds(12000); /* Simulated 12 ms workload */
    Serial.printf("[xTaskDelayUntil] t = %llu ms\n", (unsigned long long)(t0 / 1000ULL));
    BaseType_t ok = xTaskDelayUntil(&xLastWake, xPeriod);
    if (ok == pdFALSE) {
      Serial.println("WARNING: Deadline overrun detected!");
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xTaskCreatePinnedToCore(taskDrifty,        "Drifty", 4096, nullptr, 2, nullptr, 1);
  xTaskCreatePinnedToCore(taskDeterministic, "Determ", 4096, nullptr, 3, nullptr, 1);
  vTaskDelete(nullptr);
}

void loop() {}
