/* Ex 02 (Subtopic 1.3): Zero-Drift Periodic Control Loop with xTaskDelayUntil */
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

extern float Sensor_ReadIMU(void);
extern void Motor_ApplyPID(float err);
extern void Fault_LogOverrun(void);

static void vControlLoop100Hz(void *pvParams) {
    (void)pvParams;
    const TickType_t xPeriod = pdMS_TO_TICKS(10); /* Exact 100 Hz */
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;) {
        float angle = Sensor_ReadIMU();
        Motor_ApplyPID(0.0f - angle);

        /* xTaskDelayUntil returns pdFALSE if loop overran its 10ms period! */
        BaseType_t xWasDelayed = xTaskDelayUntil(&xLastWakeTime, xPeriod);
        if (xWasDelayed == pdFALSE) {
            Fault_LogOverrun();
        }
    }
}

void app_start_ex02(void) {
    xTaskCreate(vControlLoop100Hz, "PID100Hz", 512, NULL, 5, NULL);
    vTaskStartScheduler();
}
