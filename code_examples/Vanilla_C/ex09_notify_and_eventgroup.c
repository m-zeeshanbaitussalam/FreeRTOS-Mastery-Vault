/* Ex 09 (Subtopic 4.3): Direct Task Notification + EventGroup Rendezvous Barrier */
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"
#include <stdint.h>

#define BIT_NET_READY   (1UL << 0)
#define BIT_SENS_READY  (1UL << 1)
#define BIT_ALL_READY   (BIT_NET_READY | BIT_SENS_READY)

static EventGroupHandle_t xBootEvents = NULL;
static TaskHandle_t       xWorkerTask = NULL;

static void vNetworkInitTask(void *pv) {
    (void)pv;
    vTaskDelay(pdMS_TO_TICKS(150));
    /* Rendezvous barrier: set my bit and block until Sensor task is ALSO ready */
    xEventGroupSync(xBootEvents, BIT_NET_READY, BIT_ALL_READY, portMAX_DELAY);
    /* Notify worker using zero-RAM Direct Task Notification bitmask */
    xTaskNotifyIndexed(xWorkerTask, 0, 0x01U, eSetBits);
    vTaskDelete(NULL);
}

static void vSensorInitTask(void *pv) {
    (void)pv;
    vTaskDelay(pdMS_TO_TICKS(80));
    xEventGroupSync(xBootEvents, BIT_SENS_READY, BIT_ALL_READY, portMAX_DELAY);
    vTaskDelete(NULL);
}

static void vMainWorker(void *pv) {
    (void)pv;
    uint32_t flags = 0;
    for (;;) {
        if (xTaskNotifyWaitIndexed(0, 0x00U, 0xFFFFFFFFUL, &flags, portMAX_DELAY) == pdTRUE) {
            (void)flags;
        }
    }
}
