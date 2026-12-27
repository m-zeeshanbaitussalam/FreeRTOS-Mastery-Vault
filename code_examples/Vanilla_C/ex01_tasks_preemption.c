/* Ex 01 (Subtopic 1.1 & 1.2): Preemptive Tasks, Priorities & Time-Slicing */
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

extern void BSP_ToggleLED(uint8_t ch);
extern void BSP_Log(const char *msg);

static void vTelemetryTask(void *pvParams) {
    (void)pvParams;
    for (;;) {
        BSP_ToggleLED(0);
        /* Yields CPU to lower-priority tasks and enters Blocked state for 500 ms */
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void vWorkerLowTask(void *pvParams) {
    const char *tag = (const char *)pvParams;
    for (;;) {
        BSP_Log(tag);
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

int app_start_ex01(void) {
    BaseType_t ok1 = xTaskCreate(vTelemetryTask, "Telem", 256, NULL, 3, NULL);
    BaseType_t ok2 = xTaskCreate(vWorkerLowTask, "WorkA", 256, (void *)"A", 1, NULL);
    BaseType_t ok3 = xTaskCreate(vWorkerLowTask, "WorkB", 256, (void *)"B", 1, NULL);
    configASSERT(ok1 == pdPASS && ok2 == pdPASS && ok3 == pdPASS);
    vTaskStartScheduler();
    return 0; /* Never reached unless heap OOM */
}
