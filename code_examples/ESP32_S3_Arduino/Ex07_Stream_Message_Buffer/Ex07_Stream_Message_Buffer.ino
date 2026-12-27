/**
 * Ex07_Stream_Message_Buffer.ino (Subtopic 3.3)
 * Lock-free SPSC StreamBuffer feeding a variable-length framed MessageBuffer.
 */
#include <Arduino.h>
#include <freertos/stream_buffer.h>
#include <freertos/message_buffer.h>

static StreamBufferHandle_t  xByteStream = nullptr;
static MessageBufferHandle_t xMsgBuf     = nullptr;

static void taskByteProducer(void *pv) {
  (void)pv;
  const char *payload = "RTOS_PKT";
  for (;;) {
    xStreamBufferSend(xByteStream, payload, strlen(payload), pdMS_TO_TICKS(20));
    vTaskDelay(pdMS_TO_TICKS(400));
  }
}

static void taskFramer(void *pv) {
  (void)pv;
  uint8_t buf[32];
  for (;;) {
    size_t rxLen = xStreamBufferReceive(xByteStream, buf, sizeof(buf) - 1, pdMS_TO_TICKS(1000));
    if (rxLen > 0) {
      xMessageBufferSend(xMsgBuf, buf, rxLen, pdMS_TO_TICKS(20));
    }
  }
}

static void taskPacketPrinter(void *pv) {
  (void)pv;
  char msg[40];
  for (;;) {
    size_t len = xMessageBufferReceive(xMsgBuf, msg, sizeof(msg) - 1, portMAX_DELAY);
    msg[len] = '\0';
    Serial.printf("[MessageBuffer] Received %uB frame: %s\n", (unsigned)len, msg);
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  xByteStream = xStreamBufferCreate(128, 8);
  xMsgBuf     = xMessageBufferCreate(256);
  configASSERT(xByteStream && xMsgBuf);
  xTaskCreatePinnedToCore(taskPacketPrinter, "Printer", 4096, nullptr, 3, nullptr, 1);
  xTaskCreatePinnedToCore(taskFramer,        "Framer",  3072, nullptr, 2, nullptr, 1);
  xTaskCreatePinnedToCore(taskByteProducer,  "Prod",    3072, nullptr, 1, nullptr, 1);
  vTaskDelete(nullptr);
}

void loop() {}
