/**
 * Ex04_Static_ZeroHeap_Task.ino (Subtopic 2.3)
 * Allocates both a Task (StaticTask_t) and Queue (StaticQueue_t) strictly in static BSS RAM.
 */
#include <Arduino.h>

static constexpr uint32_t STACK_BYTES = 4096;
static constexpr UBaseType_t Q_LEN    = 8;

static StaticTask_t  xStaticTCB;
static StackType_t   xStaticStack[STACK_BYTES / sizeof(StackType_t)];
static StaticQueue_t xStaticQueueCtrl;
static uint8_t       ucQueueStorage[Q_LEN * sizeof(uint32_t)];
static QueueHandle_t xStaticQ = nullptr;

static void taskStaticRunner(void *pv) {
  (void)pv;
  uint32_t counter = 0;
  for (;;) {
    counter++;
    xQueueSend(xStaticQ, &counter, 0);
    uint32_t rx = 0;
    if (xQueueReceive(xStaticQ, &rx, 0) == pdPASS) {
      Serial.printf("[StaticBSS] Processed item #%lu with 0 dynamic heap allocs\n", (unsigned long)rx);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xStaticQ = xQueueCreateStatic(Q_LEN, sizeof(uint32_t), ucQueueStorage, &xStaticQueueCtrl);
  TaskHandle_t h = xTaskCreateStaticPinnedToCore(
      taskStaticRunner, "StaticTask", STACK_BYTES, nullptr, 2, xStaticStack, &xStaticTCB, 1);
  if (!xStaticQ || !h) {
    Serial.println("Static creation failed!");
    abort();
  }
  vTaskDelete(nullptr);
}

void loop() {}
