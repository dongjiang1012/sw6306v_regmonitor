#ifndef SW6306V_H
#define SW6306V_H

#include <Arduino.h>
#include <Wire.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

/* ==================== 常量 ==================== */
#define SW6306_DEV_ADDR      0x3C
#define SW6306_REG_I2C_CTRL 0x24
#define SW6306_REG_MAP_SIZE 0x200

/* ==================== 连续段类型 ==================== */
typedef struct {
    uint16_t addr;
    uint8_t  len;
} SW6306_Segment;

/* ==================== 驱动结构体 ==================== */
typedef struct {
    uint8_t  buf[2][SW6306_REG_MAP_SIZE];  /* 双缓冲 1KB */
    uint8_t  readIdx;                       /* 后台写入的 buffer */
    uint8_t  readyIdx;                      /* 上层读取的 buffer */
    SemaphoreHandle_t mutex;                /* 互斥锁，外部传入 */
} SW6306;

/* ==================== 对外接口 ==================== */

bool    sw6306_begin(SW6306 *dev, uint8_t sda, uint8_t scl, uint32_t freq);
void    sw6306_updateStatus(SW6306 *dev);
bool    sw6306_writeReg(SW6306 *dev, uint16_t addr, uint8_t data);
uint8_t sw6306_get8(const SW6306 *dev, uint16_t addr);
void    sw6306_setMutex(SW6306 *dev, SemaphoreHandle_t mutex);






/* ==================== ADC 数据 ==================== */
typedef struct {
    uint16_t vbus_raw;
    uint16_t ibus_raw;
    uint16_t vbat_raw;
    uint16_t ibat_raw;
} SW6306_AdcData;

bool    sw6306_readAdc(SW6306 *dev, SW6306_AdcData *out);


#endif
