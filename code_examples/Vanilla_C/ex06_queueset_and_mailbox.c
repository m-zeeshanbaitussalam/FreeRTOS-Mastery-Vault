/* Ex 06 (Subtopic 3.2): QueueSet Multiplexer + Length-1 Overwrite Mailbox */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include <stdint.h>

static QueueHandle_t     xCmdQueue   = NULL;
static QueueHandle_t     xMailboxQ   = NULL; /* Length 1 latest-state telemetry */
static SemaphoreHandle_t xButtonSem  = NULL;
static QueueSetHandle_t  xInputSet   = NULL;

static void vMuxDispatchTask(void *pv) {
    (void)pv;
    uint32_t cmd = 0;
    uint32_t latestHealth = 0;
    for (;;) {
        QueueSetMemberHandle_t active = xQueueSelectFromSet(xInputSet, pdMS_TO_TICKS(1000));
        if (active == (QueueSetMemberHandle_t)xCmdQueue) {
            xQueueReceive(xCmdQueue, &cmd, 0); /* 0 timeout guaranteed safe after Select! */
        } else if (active == (QueueSetMemberHandle_t)xButtonSem) {
            xSemaphoreTake(xButtonSem, 0);
        }
        /* Non-destructive read of latest state from 1-deep Mailbox */
        (void)xQueuePeek(xMailboxQ, &latestHealth, 0);
    }
}

static void vHealthPublisher(void *pv) {
    (void)pv;
    uint32_t code = 0;
    for (;;) {
        code++;
        /* Never fails or blocks; atomically overwrites stale state */
        xQueueOverwrite(xMailboxQ, &code);
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void app_start_ex06(void) {
    xCmdQueue  = xQueueCreate(8, sizeof(uint32_t));
    xButtonSem = xSemaphoreCreateBinary();
    xMailboxQ  = xQueueCreate(1, sizeof(uint32_t));
    xInputSet  = xQueueCreateSet(8 + 1); /* Sum of member capacities! */
    configASSERT(xCmdQueue && xButtonSem && xMailboxQ && xInputSet);
    xQueueAddToSet(xCmdQueue, xInputSet);
    xQueueAddToSet(xButtonSem, xInputSet);
    xTaskCreate(vMuxDispatchTask, "Mux", 256, NULL, 3, NULL);
    xTaskCreate(vHealthPublisher, "Pub", 256, NULL, 2, NULL);
    vTaskStartScheduler();
}
