/* Ex 04 (Subtopic 2.3): Zero-Heap Safety-Critical Static Allocation */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdint.h>

#define SENSOR_STACK_WORDS 256U
#define QUEUE_LEN          8U

static StaticTask_t xSensorTCB;
static StackType_t  xSensorStack[SENSOR_STACK_WORDS];
static StaticQueue_t xSampleQueueCtrl;
static uint8_t       ucSampleQueueStorage[QUEUE_LEN * sizeof(uint32_t)];

/* Required when configSUPPORT_STATIC_ALLOCATION == 1 */
static StaticTask_t xIdleTCB;
static StackType_t  xIdleStack[configMINIMAL_STACK_SIZE];
void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t  **ppxIdleTaskStackBuffer,
                                   uint32_t     *pulIdleTaskStackSize) {
    *ppxIdleTaskTCBBuffer   = &xIdleTCB;
    *ppxIdleTaskStackBuffer = xIdleStack;
    *pulIdleTaskStackSize   = configMINIMAL_STACK_SIZE;
}

static StaticTask_t xTimerTCB;
static StackType_t  xTimerStack[configTIMER_TASK_STACK_DEPTH];
void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
                                    StackType_t  **ppxTimerTaskStackBuffer,
                                    uint32_t     *pulTimerTaskStackSize) {
    *ppxTimerTaskTCBBuffer   = &xTimerTCB;
    *ppxTimerTaskStackBuffer = xTimerStack;
    *pulTimerTaskStackSize   = configTIMER_TASK_STACK_DEPTH;
}

static QueueHandle_t xSampleQ = NULL;

static void vStaticProducer(void *pv) {
    (void)pv;
    uint32_t seq = 0;
    for (;;) {
        seq++;
        (void)xQueueSend(xSampleQ, &seq, pdMS_TO_TICKS(10));
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void app_start_ex04(void) {
    xSampleQ = xQueueCreateStatic(QUEUE_LEN, sizeof(uint32_t), ucSampleQueueStorage, &xSampleQueueCtrl);
    TaskHandle_t h = xTaskCreateStatic(vStaticProducer, "StaticProd", SENSOR_STACK_WORDS,
                                       NULL, 2, xSensorStack, &xSensorTCB);
    configASSERT(xSampleQ != NULL && h != NULL);
    vTaskStartScheduler();
}
