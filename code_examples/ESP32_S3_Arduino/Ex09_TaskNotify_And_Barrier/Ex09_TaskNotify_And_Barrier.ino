/**
 * Ex09_TaskNotify_And_Barrier.ino (Subtopic 4.3)
 * Uses EventGroupSync for 2-task startup barrier + zero-RAM Direct Task Notification flags.
 */
#include <Arduino.h>
#include <freertos/event_groups.h>

static constexpr EventBits_t BIT_SENS = (1UL << 0);
static constexpr EventBits_t BIT_COMM = (1UL << 1);
static constexpr EventBits_t BIT_ALL  = (BIT_SENS | BIT_COMM);

static EventGroupHandle_t xSyncGroup = nullptr;
static TaskHandle_t       hConsumer  = nullptr;

static void taskSubsysA(void *pv) {
  (void)pv;
  vTaskDelay(pdMS_TO_TICKS(120));
  xEventGroupSync(xSyncGroup, BIT_SENS, BIT_ALL, portMAX_DELAY);
  for (;;) {
    xTaskNotify(hConsumer, 0x01UL, eSetBits);
    vTaskDelay(pdMS_TO_TICKS(800));
  }
}

static void taskSubsysB(void *pv) {
  (void)pv;
  vTaskDelay(pdMS_TO_TICKS(280));
  xEventGroupSync(xSyncGroup, BIT_COMM, BIT_ALL, portMAX_DELAY);
  for (;;) {
    xTaskNotify(hConsumer, 0x02UL, eSetBits);
    vTaskDelay(pdMS_TO_TICKS(1200));
  }
}

static void taskNotifyConsumer(void *pv) {
  (void)pv;
  uint32_t bits = 0;
  for (;;) {
    if (xTaskNotifyWait(0x00, 0xFFFFFFFFUL, &bits, portMAX_DELAY) == pdTRUE) {
      Serial.printf("[TaskNotify] Triggered flags = 0x%02lX\n", (unsigned long)bits);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xSyncGroup = xEventGroupCreate();
  configASSERT(xSyncGroup != nullptr);
  xTaskCreatePinnedToCore(taskNotifyConsumer, "Consumer", 4096, nullptr, 3, &hConsumer, 1);
  xTaskCreatePinnedToCore(taskSubsysA,        "SubA",     3072, nullptr, 2, nullptr,    1);
  xTaskCreatePinnedToCore(taskSubsysB,        "SubB",     3072, nullptr, 2, nullptr,    1);
  vTaskDelete(nullptr);
}

void loop() {}
