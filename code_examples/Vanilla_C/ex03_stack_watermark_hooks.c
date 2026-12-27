/* Ex 03 (Subtopic 2.1): Stack High-Water Mark Audit & Overflow Hook */
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

extern void Fault_PanicBlink(const char *taskName);
extern void Diag_ReportStackWords(const char *name, UBaseType_t wordsFree);

static TaskHandle_t xSensorHandle = NULL;

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    (void)xTask;
    /* Executed inside context switch on Method 2 canary corruption (0xA5A5A5A5) */
    Fault_PanicBlink(pcTaskName);
    taskDISABLE_INTERRUPTS();
    for (;;) {}
}

void vApplicationMallocFailedHook(void) {
    taskDISABLE_INTERRUPTS();
    for (;;) {}
}

static void vMonitorTask(void *pvParams) {
    (void)pvParams;
    for (;;) {
        UBaseType_t minFreeSelf   = uxTaskGetStackHighWaterMark(NULL);
        UBaseType_t minFreeSensor = uxTaskGetStackHighWaterMark(xSensorHandle);
        Diag_ReportStackWords("Monitor", minFreeSelf);
        Diag_ReportStackWords("Sensor", minFreeSensor);
        configASSERT(minFreeSelf >= 32U && minFreeSensor >= 32U);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
