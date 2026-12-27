/* Ex 10 (Subtopic 5.1, 5.2 & 5.3): Deferred *FromISR + Software Timer Watchdog */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include <stdint.h>

static TaskHandle_t  xFaultHandlerTask = NULL;
static TimerHandle_t xCommWatchdog     = NULL;

static void vWatchdogExpiredCb(TimerHandle_t xTimer) {
    (void)xTimer;
    /* Executed inside Tmr Svc task — NEVER block here! */
    xTaskNotify(xFaultHandlerTask, 0xDEAD0001UL, eSetBits);
}

void EXTI0_IRQHandler_Sim(void) {
    BaseType_t xWoken = pdFALSE;
    /* Reset watchdog timer safely from ISR & signal fault handler if priority higher */
    xTimerResetFromISR(xCommWatchdog, &xWoken);
    vTaskNotifyGiveFromISR(xFaultHandlerTask, &xWoken);
    portYIELD_FROM_ISR(xWoken);
}

static void vDeferredFaultTask(void *pv) {
    (void)pv;
    for (;;) {
        uint32_t count = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        (void)count;
    }
}

void app_start_ex10(void) {
    xTaskCreate(vDeferredFaultTask, "FaultTask", 256, NULL, 5, &xFaultHandlerTask);
    xCommWatchdog = xTimerCreate("ComWDT", pdMS_TO_TICKS(1000), pdFALSE, NULL, vWatchdogExpiredCb);
    configASSERT(xFaultHandlerTask && xCommWatchdog);
    xTimerStart(xCommWatchdog, 0);
    vTaskStartScheduler();
}
