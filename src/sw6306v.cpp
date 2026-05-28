#include "SW6306V.h"
#include "SW6306V_REG.h"

/* ==================== 段表（静态，只读） ==================== */

static const SW6306_Segment LOW_SEGS[] = {
    {0x01, 1},  {0x0E, 8},  {0x18, 3},  {0x1C, 2},
    {0x20, 6},  {0x28, 8},  {0x30, 3},  {0x40, 13},
    {0x4F, 4},  {0x86, 7},  {0x94, 1},  {0x99, 1},
    {0xA2, 1},  {0xA4, 3},  {0xA9, 4},
};
#define LOW_SEGS_COUNT  (sizeof(LOW_SEGS) / sizeof(LOW_SEGS[0]))

static const SW6306_Segment HIGH_SEGS[] = {
    {0x100, 5}, {0x106, 22}, {0x11D, 4}, {0x122, 3},
    {0x12A, 7}, {0x132, 26}, {0x14D, 5}, {0x153, 4},
};
#define HIGH_SEGS_COUNT (sizeof(HIGH_SEGS) / sizeof(HIGH_SEGS[0]))

/* ==================== 内部函数 ==================== */

static bool i2cWriteByte(uint8_t reg, uint8_t data) {
    Wire.beginTransmission(SW6306_DEV_ADDR);
    Wire.write(reg);
    Wire.write(data);
    return (Wire.endTransmission() == 0);
}

static int i2cReadByte(uint8_t reg) {
    Wire.beginTransmission(SW6306_DEV_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return -1;
    if (Wire.requestFrom(SW6306_DEV_ADDR, (uint8_t)1) != 1) return -1;
    return Wire.read();
}

static bool readBurst(uint8_t reg, uint8_t len, uint8_t *dst) {
    Wire.beginTransmission(SW6306_DEV_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(SW6306_DEV_ADDR, len) != len) return false;
    for (uint8_t i = 0; i < len; i++) {
        dst[i] = Wire.read();
    }
    return true;
}

static bool unlockRegisters(bool highPage) {
    if (!i2cWriteByte(SW6306_REG_I2C_CTRL, 0x20)) return false;
    if (!i2cWriteByte(SW6306_REG_I2C_CTRL, 0x40)) return false;
    if (!i2cWriteByte(SW6306_REG_I2C_CTRL, 0x80)) return false;
    if (highPage) {
        if (!i2cWriteByte(SW6306_REG_I2C_CTRL, 0x81)) return false;
    }
    return true;
}

static bool exitHighPageMode(void) {
    Wire.beginTransmission(SW6306_DEV_ADDR);
    Wire.write(0xFF);
    Wire.write(0x00);
    return Wire.endTransmission() == 0;
}

static bool isHighPage(uint16_t addr) {
    return addr >= 0x100;
}

static void mutexLock(SW6306 *dev) {
    if (dev->mutex) xSemaphoreTake(dev->mutex, portMAX_DELAY);
}

static void mutexUnlock(SW6306 *dev) {
    if (dev->mutex) xSemaphoreGive(dev->mutex);
}

/* ==================== 对外接口实现 ==================== */

bool sw6306_begin(SW6306 *dev, uint8_t sda, uint8_t scl, uint32_t freq) {
    Wire.begin(sda, scl);
    Wire.setClock(freq);
    memset(dev->buf, 0, sizeof(dev->buf));
    dev->readIdx  = 0;
    dev->readyIdx = 1;
    dev->mutex    = NULL;
    exitHighPageMode();
    return true;
}

void sw6306_updateStatus(SW6306 *dev) {
    mutexLock(dev);

    uint8_t *dst = dev->buf[dev->readIdx];

    /* 低页组：先确保在低页，逐段读 */
    exitHighPageMode();
    for (uint8_t i = 0; i < LOW_SEGS_COUNT; i++) {
        readBurst(LOW_SEGS[i].addr, LOW_SEGS[i].len,
                  dst + LOW_SEGS[i].addr);
    }

    /* 高页组：解锁高页，逐段读，读完退出 */
    unlockRegisters(true);
    for (uint8_t i = 0; i < HIGH_SEGS_COUNT; i++) {
        readBurst(HIGH_SEGS[i].addr & 0xFF, HIGH_SEGS[i].len,
                  dst + HIGH_SEGS[i].addr);
    }
    exitHighPageMode();

    /* 交换缓冲区 */
    uint8_t tmp    = dev->readIdx;
    dev->readIdx   = dev->readyIdx;
    dev->readyIdx  = tmp;

    mutexUnlock(dev);
}

bool sw6306_writeReg(SW6306 *dev, uint16_t addr, uint8_t data) {
    mutexLock(dev);

    bool high = isHighPage(addr);
    if (!unlockRegisters(high)) {
        mutexUnlock(dev);
        return false;
    }

    bool ok = i2cWriteByte(addr & 0xFF, data);

    if (high) exitHighPageMode();

    mutexUnlock(dev);
    return ok;
}

uint8_t sw6306_get8(const SW6306 *dev, uint16_t addr) {
    if (addr >= SW6306_REG_MAP_SIZE) return 0;
    return dev->buf[dev->readyIdx][addr];
}

void sw6306_setMutex(SW6306 *dev, SemaphoreHandle_t mutex) {
    dev->mutex = mutex;
}





/* ==================== ADC 读取 ==================== */

/* 内部辅助：写通道号后读12bit ADC值 */
static uint16_t readAdcChannel(uint8_t ch) {
    i2cWriteByte(SW6306_CTRG_ADC_SET, ch);
    uint8_t lo = i2cReadByte(SW6306_STRG_ADCL);
    uint8_t hi = i2cReadByte(SW6306_STRG_ADCH);
    return (uint16_t)lo | ((uint16_t)(hi & 0x0F) << 8);
}

bool sw6306_readAdc(SW6306 *dev, SW6306_AdcData *out) {
    mutexLock(dev);

    if (!unlockRegisters(false)) {   /* ADC 都在低页 */
        mutexUnlock(dev);
        return false;
    }

    out->vbus_raw = readAdcChannel(SW6306_ADC_CH_VBUS);
    out->ibus_raw = readAdcChannel(SW6306_ADC_CH_IBUS);
    out->vbat_raw = readAdcChannel(SW6306_ADC_CH_VBAT);
    out->ibat_raw = readAdcChannel(SW6306_ADC_CH_IBAT);

    mutexUnlock(dev);
    return true;
}
