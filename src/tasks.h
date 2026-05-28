#ifndef TASKS_H
#define TASKS_H

#include <Arduino.h>
#include "SW6306V.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

/* 写入请求结构 */
typedef struct {
    uint16_t addr;
    uint8_t  data;
} WriteReq;

/* 全局资源（定义在 main.cpp） */
extern SW6306          chip;
extern QueueHandle_t   writeQueue;

/* 任务函数 */
void readTask(void *pvParameters);
void writeTask(void *pvParameters);

#endif
