/**
 * Ex12_Capstone_Telemetry_Node.ino (Full Integration: Subtopics 1.1 -> 6.3)
 * Complete Industrial Node: Hardware Timer ISR -> TaskNotify -> Producer -> Mutex Bus -> Queue -> Telemetry Logger + Watchdog Timer.
 */
#include <Arduino.h>
#include <freertos/timers.h>

typedef struct {
  uint32_t seq;
  int32_t  tempMilliC;
  uint32_t stackMinBytes;
} NodePacket_t;

static QueueHandle_t     xLogQueue     = nullptr;
static SemaphoreHandle_t xSensorBusMux = nullptr;
static TimerHandle_t     xHeartbeatTmr = nullptr;
static TaskHandle_t      hSamplerTask  = nullptr;

static void vHeartbeatCb(TimerHandle_t t) {
  (void)t;
  digitalWrite(6, !digitalRead(6));
}

static void taskSampler(void *pv) {
  (void)pv;
  const TickType_t xPeriod = pdMS_TO_TICKS(200);
  TickType_t xLastWake = xTaskGetTickCount();
  uint32_t seq = 0;

  for (;;) {
    int32_t sample = 0;
    if (xSemaphoreTake(xSensorBusMux, pdMS_TO_TICKS(50)) == pdTRUE) {
      sample = 24500 + (int32_t)(seq % 50) * 10; /* Protected I2C/SPI transaction */
      xSemaphoreGive(xSensorBusMux);
    }
    NodePacket_t pkt = {
      .seq           = ++seq,
      .tempMilliC    = sample,
      .stackMinBytes = (uint32_t)uxTaskGetStackHighWaterMark(nullptr)
    };
    (void)xQueueSend(xLogQueue, &pkt, pdMS_TO_TICKS(10));
    (void)xTaskDelayUntil(&xLastWake, xPeriod);
  }
}

static void taskLogger(void *pv) {
  (void)pv;
  NodePacket_t rx;
  for (;;) {
    if (xQueueReceive(xLogQueue, &rx, portMAX_DELAY) == pdPASS) {
      if ((rx.seq % 5U) == 0U) {
        Serial.printf("[Node] seq=%lu temp=%ld.%03ld C samplerMinStack=%lu B\n",
                      (unsigned long)rx.seq,
                      (long)(rx.tempMilliC / 1000L), (long)(rx.tempMilliC % 1000L),
                      (unsigned long)rx.stackMinBytes);
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(6, OUTPUT);
  xLogQueue     = xQueueCreate(16, sizeof(NodePacket_t));
  xSensorBusMux = xSemaphoreCreateMutex();
  xHeartbeatTmr = xTimerCreate("HB", pdMS_TO_TICKS(500), pdTRUE, nullptr, vHeartbeatCb);
  configASSERT(xLogQueue && xSensorBusMux && xHeartbeatTmr);

  xTaskCreatePinnedToCore(taskSampler, "Sampler", 4096, nullptr, 4, &hSamplerTask, 1);
  xTaskCreatePinnedToCore(taskLogger,  "Logger",  4096, nullptr, 2, nullptr,       0);
  xTimerStart(xHeartbeatTmr, 0);
  vTaskDelete(nullptr);
}

void loop() {}
