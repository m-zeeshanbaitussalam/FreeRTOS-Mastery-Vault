/**
 * Ex03_Stack_Watermark_Monitor.ino (Subtopics 2.1 & 2.2)
 * Live stack high-water mark auditing and ESP32 heap integrity monitoring.
 */
#include <Arduino.h>

static TaskHandle_t hWorker = nullptr;

static void taskHeavyWorker(void *pv) {
  (void)pv;
  for (;;) {
    volatile uint8_t scratch[512];
    for (size_t i = 0; i < sizeof(scratch); i++) {
      scratch[i] = (uint8_t)(i & 0xFF);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

static void taskAuditor(void *pv) {
  (void)pv;
  for (;;) {
    UBaseType_t freeBytesWorker = uxTaskGetStackHighWaterMark(hWorker);
    UBaseType_t freeBytesSelf   = uxTaskGetStackHighWaterMark(nullptr);
    size_t freeHeap = xPortGetFreeHeapSize();
    size_t minHeap  = xPortGetMinimumEverFreeHeapSize();
    Serial.printf("[Audit] WorkerMinFree=%u B | AuditorMinFree=%u B | Heap=%u B (Min=%u B)\n",
                  (unsigned)freeBytesWorker, (unsigned)freeBytesSelf,
                  (unsigned)freeHeap, (unsigned)minHeap);
    vTaskDelay(pdMS_TO_TICKS(1500));
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xTaskCreatePinnedToCore(taskHeavyWorker, "Heavy",   3072, nullptr, 2, &hWorker, 1);
  xTaskCreatePinnedToCore(taskAuditor,     "Auditor", 4096, nullptr, 3, nullptr,  1);
  vTaskDelete(nullptr);
}

void loop() {}
