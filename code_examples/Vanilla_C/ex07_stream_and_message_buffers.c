/* Ex 07 (Subtopic 3.3): Lock-Free SPSC StreamBuffer & MessageBuffer */
#include "FreeRTOS.h"
#include "task.h"
#include "stream_buffer.h"
#include "message_buffer.h"
#include <string.h>
#include <stdint.h>

static StreamBufferHandle_t  xUartStream = NULL;
static MessageBufferHandle_t xFrameMsgBuf = NULL;

void UART_RX_IRQHandler_Sim(uint8_t byte) {
    BaseType_t xWoken = pdFALSE;
    (void)xStreamBufferSendFromISR(xUartStream, &byte, 1U, &xWoken);
    portYIELD_FROM_ISR(xWoken);
}

static void vStreamParserTask(void *pv) {
    (void)pv;
    uint8_t rxChunk[32];
    for (;;) {
        /* Wakes only when >= 16 bytes accumulate OR 50ms timeout expires */
        size_t n = xStreamBufferReceive(xUartStream, rxChunk, sizeof(rxChunk), pdMS_TO_TICKS(50));
        if (n > 0U) {
            (void)xMessageBufferSend(xFrameMsgBuf, rxChunk, n, pdMS_TO_TICKS(10));
        }
    }
}

static void vFrameConsumerTask(void *pv) {
    (void)pv;
    uint8_t frame[64];
    for (;;) {
        size_t msgLen = xMessageBufferReceive(xFrameMsgBuf, frame, sizeof(frame), portMAX_DELAY);
        (void)msgLen; /* Exact packet boundary preserved automatically! */
    }
}

void app_start_ex07(void) {
    xUartStream  = xStreamBufferCreate(256, 16); /* 256B ring, trigger=16B */
    xFrameMsgBuf = xMessageBufferCreate(512);
    configASSERT(xUartStream != NULL && xFrameMsgBuf != NULL);
    xTaskCreate(vStreamParserTask,  "Parser", 256, NULL, 4, NULL);
    xTaskCreate(vFrameConsumerTask, "Frame",  256, NULL, 3, NULL);
    vTaskStartScheduler();
}
