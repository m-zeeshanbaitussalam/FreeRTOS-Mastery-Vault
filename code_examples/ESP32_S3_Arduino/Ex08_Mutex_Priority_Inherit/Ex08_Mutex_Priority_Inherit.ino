/**
 * Ex08_Mutex_Priority_Inherit.ino (Subtopics 4.1 & 4.2)
 * Proves Priority Inheritance boosts Low-priority Mutex owner when High-priority blocks.
 */
#include <Arduino.h>

static SemaphoreHandle_t xResourceMutex = nullptr;

static void taskLowOwner(void *pv) {
  (void)pv;
  for (;;) {
    if (xSemaphoreTake(xResourceMutex, portMAX_DELAY) == pdTRUE) {
      UBaseType_t basePrio = uxTaskPriorityGet(nullptr);
      /* Hold mutex while High wakes and attempts to acquire */
      vTaskDelay(pdMS_TO_TICKS(150));
      UBaseType_t boostedPrio = uxTaskPriorityGet(nullptr);
      Serial.printf("[LowTask] BasePrio=%u -> EffectivePrioWhileHeld=%u\n",
                    (unsigned)basePrio, (unsigned)boostedPrio);
      xSemaphoreGive(xResourceMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

static void taskMediumDistractor(void *pv) {
  (void)pv;
  for (;;) {
    /* Cannot starve LowTask once Priority Inheritance elevates LowTask to Prio 5! */
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

static void taskHighWaiter(void *pv) {
  (void)pv;
  vTaskDelay(pdMS_TO_TICKS(30)); /* Let LowTask take mutex first */
  for (;;) {
    if (xSemaphoreTake(xResourceMutex, portMAX_DELAY) == pdTRUE) {
      Serial.println("[HighTask] Acquired mutex safely without unbounded inversion!");
      xSemaphoreGive(xResourceMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xResourceMutex = xSemaphoreCreateMutex();
  configASSERT(xResourceMutex != nullptr);
  xTaskCreatePinnedToCore(taskLowOwner,         "Low",  4096, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(taskMediumDistractor, "Med",  2048, nullptr, 3, nullptr, 1);
  xTaskCreatePinnedToCore(taskHighWaiter,       "High", 4096, nullptr, 5, nullptr, 1);
  vTaskDelete(nullptr);
}

void loop() {}
