/**
 * Ex10_GPIO_ISR_And_SW_Timer.ino (Subtopics 5.1, 5.2 & 5.3)
 * Deferred GPIO ISR using IRAM_ATTR + vTaskNotifyGiveFromISR + Software Timer Debounce/WDT.
 */
#include <Arduino.h>
#include <freertos/timers.h>

static constexpr uint8_t PIN_BTN = 0; /* Boot button on ESP32-S3 DevKit */
static constexpr uint8_t PIN_LED = 6;

static TaskHandle_t  hBtnTask     = nullptr;
static TimerHandle_t xDebounceTmr = nullptr;

static void vDebounceExpired(TimerHandle_t xTimer) {
  (void)xTimer;
  /* Executed inside Tmr Svc task — non-blocking! */
  if (hBtnTask != nullptr) {
    xTaskNotifyGive(hBtnTask);
  }
}

static void IRAM_ATTR onButtonEdgeISR(void) {
  BaseType_t xWoken = pdFALSE;
  /* Restart 40ms one-shot debounce timer cleanly from ISR */
  xTimerResetFromISR(xDebounceTmr, &xWoken);
  if (xWoken == pdTRUE) {
    portYIELD_FROM_ISR();
  }
}

static void taskButtonHandler(void *pv) {
  (void)pv;
  pinMode(PIN_LED, OUTPUT);
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    digitalWrite(PIN_LED, !digitalRead(PIN_LED));
    Serial.println("[Deferred ISR + SW Timer] Clean debounced button press!");
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(PIN_BTN, INPUT_PULLUP);
  xTaskCreatePinnedToCore(taskButtonHandler, "BtnHdlr", 4096, nullptr, 4, &hBtnTask, 1);
  xDebounceTmr = xTimerCreate("DebTmr", pdMS_TO_TICKS(40), pdFALSE, nullptr, vDebounceExpired);
  configASSERT(hBtnTask && xDebounceTmr);
  attachInterrupt(digitalPinToInterrupt(PIN_BTN), onButtonEdgeISR, FALLING);
  vTaskDelete(nullptr);
}

void loop() {}
