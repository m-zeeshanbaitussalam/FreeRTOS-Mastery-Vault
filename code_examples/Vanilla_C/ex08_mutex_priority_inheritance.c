/* Ex 08 (Subtopic 4.1 & 4.2): Mutex Priority Inheritance & Deadlock-Safe Lock Ordering */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include <stdint.h>

static SemaphoreHandle_t xBusMutexA = NULL;
static SemaphoreHandle_t xBusMutexB = NULL;

extern void I2C_Transfer(uint8_t addr);

static void vLowTask(void *pv) {
    (void)pv;
    for (;;) {
        /* Global lock order: ALWAYS Lock A -> Lock B to make cyclic deadlock impossible */
        if (xSemaphoreTake(xBusMutexA, portMAX_DELAY) == pdTRUE) {
            I2C_Transfer(0x48);
            if (xSemaphoreTake(xBusMutexB, pdMS_TO_TICKS(100)) == pdTRUE) {
                I2C_Transfer(0x50);
                xSemaphoreGive(xBusMutexB);
            }
            xSemaphoreGive(xBusMutexA);
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

static void vHighTask(void *pv) {
    (void)pv;
    for (;;) {
        /* If Low holds MutexA, kernel boosts Low to Priority 5 until Low calls Give() */
        if (xSemaphoreTake(xBusMutexA, pdMS_TO_TICKS(50)) == pdTRUE) {
            I2C_Transfer(0x68);
            xSemaphoreGive(xBusMutexA);
        }
        vTaskDelay(pdMS_TO_TICKS(25));
    }
}

void app_start_ex08(void) {
    xBusMutexA = xSemaphoreCreateMutex();
    xBusMutexB = xSemaphoreCreateMutex();
    configASSERT(xBusMutexA && xBusMutexB);
    xTaskCreate(vLowTask,  "LowI2C",  256, NULL, 1, NULL);
    xTaskCreate(vHighTask, "HighIMU", 256, NULL, 5, NULL);
    vTaskStartScheduler();
}
