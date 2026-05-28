#include <Arduino.h>
#include "SW6306V.h"
#include "SW6306V_REG.h"
#include "tasks.h"

/* ==================== 全局资源 ==================== */

SW6306            chip;             /* 非 static，供 tasks.cpp 使用 */
SemaphoreHandle_t sw6306_mutex;
QueueHandle_t     writeQueue;

/* ==================== Arduino 入口 ==================== */

void setup() {
    Serial.begin(115200);

    sw6306_begin(&chip, 41, 4, 100000);

    sw6306_mutex = xSemaphoreCreateMutex();
    sw6306_setMutex(&chip, sw6306_mutex);

    writeQueue = xQueueCreate(5, sizeof(WriteReq));

    xTaskCreatePinnedToCore(readTask,  "sw6306_read",  4096, NULL, 2, NULL, 1);
    xTaskCreatePinnedToCore(writeTask, "sw6306_write", 4096, NULL, 1, NULL, 1);

    WriteReq req = { 0x22, 0x10 };
    xQueueSend(writeQueue, &req, 0);
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}
