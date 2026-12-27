/**
 * Ex06_QueueSet_And_Mailbox.ino (Subtopic 3.2)
 * Combines a QueueSet multiplexer (command queue + alert semaphore) with a 1-item Mailbox.
 */
#include <Arduino.h>

static QueueHandle_t     xCmdQ     = nullptr;
static QueueHandle_t     xStateBox = nullptr;
static SemaphoreHandle_t xAlertSem = nullptr;
static QueueSetHandle_t  xSet      = nullptr;

static void taskCommandGen(void *pv) {
  (void)pv;
  uint32_t cmd = 100;
  for (;;) {
    cmd++;
    xQueueSend(xCmdQ, &cmd, 0);
    xQueueOverwrite(xStateBox, &cmd);
    if ((cmd % 3U) == 0U) {
      xSemaphoreGive(xAlertSem);
    }
    vTaskDelay(pdMS_TO_TICKS(600));
  }
}

static void taskDispatcher(void *pv) {
  (void)pv;
  for (;;) {
    QueueSetMemberHandle_t m = xQueueSelectFromSet(xSet, pdMS_TO_TICKS(2000));
    if (m == (QueueSetMemberHandle_t)xCmdQ) {
      uint32_t c = 0;
      xQueueReceive(xCmdQ, &c, 0);
      uint32_t latest = 0;
      xQueuePeek(xStateBox, &latest, 0);
      Serial.printf("[Mux] Cmd=%lu | LatestMailbox=%lu\n", (unsigned long)c, (unsigned long)latest);
    } else if (m == (QueueSetMemberHandle_t)xAlertSem) {
      xSemaphoreTake(xAlertSem, 0);
      Serial.println("[Mux] ALERT semaphore fired!");
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xCmdQ     = xQueueCreate(6, sizeof(uint32_t));
  xAlertSem = xSemaphoreCreateBinary();
  xStateBox = xQueueCreate(1, sizeof(uint32_t));
  xSet      = xQueueCreateSet(6 + 1);
  configASSERT(xCmdQ && xAlertSem && xStateBox && xSet);
  xQueueAddToSet(xCmdQ, xSet);
  xQueueAddToSet(xAlertSem, xSet);

  xTaskCreatePinnedToCore(taskDispatcher, "Disp", 4096, nullptr, 3, nullptr, 1);
  xTaskCreatePinnedToCore(taskCommandGen, "Gen",  3072, nullptr, 2, nullptr, 1);
  vTaskDelete(nullptr);
}

void loop() {}
