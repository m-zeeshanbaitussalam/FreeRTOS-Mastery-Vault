/* Ex 05 (Subtopic 3.1): Structured Copy-by-Value Queue Pipeline */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdint.h>

typedef enum { SRC_TEMP = 1, SRC_PRESSURE = 2 } SensorSrc_t;

typedef struct {
    SensorSrc_t src;
    TickType_t  timestamp;
    int32_t     milliValue;
} SensorPacket_t;

static QueueHandle_t xTelemetryQ = NULL;

static void vProducerTemp(void *pv) {
    (void)pv;
    for (;;) {
        SensorPacket_t pkt = { .src = SRC_TEMP, .timestamp = xTaskGetTickCount(), .milliValue = 25400 };
        if (xQueueSend(xTelemetryQ, &pkt, pdMS_TO_TICKS(20)) != pdPASS) {
            /* Handle drop counter safely */
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

static void vConsumerLogger(void *pv) {
    (void)pv;
    SensorPacket_t rx;
    for (;;) {
        if (xQueueReceive(xTelemetryQ, &rx, portMAX_DELAY) == pdPASS) {
            (void)rx; /* Process local copy safely without race conditions */
        }
    }
}

void app_start_ex05(void) {
    xTelemetryQ = xQueueCreate(16, sizeof(SensorPacket_t));
    configASSERT(xTelemetryQ != NULL);
    xTaskCreate(vProducerTemp,   "TempProd", 256, NULL, 2, NULL);
    xTaskCreate(vConsumerLogger, "LogCons",  256, NULL, 3, NULL);
    vTaskStartScheduler();
}
