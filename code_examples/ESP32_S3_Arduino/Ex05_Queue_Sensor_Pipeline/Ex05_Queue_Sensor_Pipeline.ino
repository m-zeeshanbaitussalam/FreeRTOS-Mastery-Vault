/**
 * Ex05_Queue_Sensor_Pipeline.ino (Subtopic 3.1)
 * Multi-producer structured telemetry queue using safe Copy-by-Value semantics.
 */
#include <Arduino.h>

typedef struct {
  uint8_t  sensorId;
  uint32_t tickMs;
  float    reading;
} TelemetryMsg_t;

static QueueHandle_t xTelemQ = nullptr;

static void taskSensorProd(void *pv) {
  uint8_t id = (uint8_t)(uintptr_t)pv;
  uint32_t seq = 0;
  for (;;) {
    TelemetryMsg_t msg;
    msg.sensorId = id;
    msg.tickMs   = (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
    msg.reading  = 20.0f + (float)((seq++ + id * 7) % 15) * 0.5f;

    if (xQueueSend(xTelemQ, &msg, pdMS_TO_TICKS(25)) != pdPASS) {
      Serial.printf("WARN: Queue full! Dropped packet from Sensor %u\n", id);
    }
    vTaskDelay(pdMS_TO_TICKS(id == 1 ? 300 : 500));
  }
}

static void taskTelemetrySink(void *pv) {
  (void)pv;
  TelemetryMsg_t rx;
  for (;;) {
    if (xQueueReceive(xTelemQ, &rx, portMAX_DELAY) == pdPASS) {
      Serial.printf("[Sink] Sensor=%u @ %lu ms -> val=%.2f\n",
                    rx.sensorId, (unsigned long)rx.tickMs, rx.reading);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xTelemQ = xQueueCreate(12, sizeof(TelemetryMsg_t));
  configASSERT(xTelemQ != nullptr);
  xTaskCreatePinnedToCore(taskSensorProd,    "Prod1", 3072, (void *)(uintptr_t)1, 2, nullptr, 1);
  xTaskCreatePinnedToCore(taskSensorProd,    "Prod2", 3072, (void *)(uintptr_t)2, 2, nullptr, 1);
  xTaskCreatePinnedToCore(taskTelemetrySink, "Sink",  4096, nullptr,              3, nullptr, 1);
  vTaskDelete(nullptr);
}

void loop() {}
