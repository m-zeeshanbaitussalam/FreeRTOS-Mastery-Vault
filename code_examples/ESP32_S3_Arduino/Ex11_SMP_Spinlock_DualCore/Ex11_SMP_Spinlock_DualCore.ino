/**
 * Ex11_SMP_Spinlock_DualCore.ino (Subtopic 6.1)
 * Protects shared multi-word state across Core 0 and Core 1 with portMUX_TYPE spinlock.
 */
#include <Arduino.h>

typedef struct {
  uint32_t seq;
  uint32_t checksum;
} SharedFrame_t;

static portMUX_TYPE  gFrameMux = portMUX_INITIALIZER_UNLOCKED;
static SharedFrame_t gShared   = {0, 0};

static void taskCore0Writer(void *pv) {
  (void)pv;
  uint32_t count = 0;
  for (;;) {
    count++;
    taskENTER_CRITICAL(&gFrameMux);
    gShared.seq      = count;
    gShared.checksum = count ^ 0xA5A55A5AUL;
    taskEXIT_CRITICAL(&gFrameMux);
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}

static void taskCore1Verifier(void *pv) {
  (void)pv;
  for (;;) {
    SharedFrame_t snap;
    taskENTER_CRITICAL(&gFrameMux);
    snap = gShared;
    taskEXIT_CRITICAL(&gFrameMux);

    if (snap.checksum != (snap.seq ^ 0xA5A55A5AUL)) {
      Serial.println("FATAL: Torn read detected!");
    } else if ((snap.seq % 100U) == 0U && snap.seq > 0U) {
      Serial.printf("[SMP Core1] Verified atomic seq=%lu\n", (unsigned long)snap.seq);
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xTaskCreatePinnedToCore(taskCore0Writer,   "C0Write", 3072, nullptr, 2, nullptr, 0);
  xTaskCreatePinnedToCore(taskCore1Verifier, "C1Read",  4096, nullptr, 2, nullptr, 1);
  vTaskDelete(nullptr);
}

void loop() {}
