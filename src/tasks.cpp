#include "tasks.h"
#include "SW6306V_REG.h"






void readTask(void *pvParameters) {
    for (;;) {
        sw6306_updateStatus(&chip);

        /* 原有状态打印 */
        Serial.printf("[Status] NOLOAD=0x%02X  VBUS_CHG=0x%02X  BATLVL=%d%%\n",
            sw6306_get8(&chip, 0x100),
            sw6306_get8(&chip, SW6306_STRG_VBUS_CHG),
            sw6306_get8(&chip, SW6306_STRG_BATLVL_NOW));

        /* ADC 功率读取 */
        SW6306_AdcData adc;
        if (sw6306_readAdc(&chip, &adc)) {
            uint32_t vbus_mV = adc.vbus_raw * SW6306_ADC_RES_VBUS_MV;
            uint32_t ibus_mA = adc.ibus_raw * SW6306_ADC_RES_IBUS_MA;
            uint32_t vbat_mV = adc.vbat_raw * SW6306_ADC_RES_VBAT_MV;
            uint32_t ibat_mA = adc.ibat_raw * SW6306_ADC_RES_IBAT_MA;

            int32_t pbus_mW = (int32_t)(vbus_mV * ibus_mA / 1000);
            int32_t pbat_mW = (int32_t)(vbat_mV * ibat_mA / 1000);

            Serial.printf("[Power]  BUS: %lumV %lumA %ldmW | BAT: %lumV %lumA %ldmW\n",
                vbus_mV, ibus_mA, pbus_mW,
                vbat_mV, ibat_mA, pbat_mW);
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}















void writeTask(void *pvParameters) {
    WriteReq req;
    for (;;) {
        if (xQueueReceive(writeQueue, &req, portMAX_DELAY) == pdTRUE) {
            bool ok = sw6306_writeReg(&chip, req.addr, req.data);
            Serial.printf("[Write] 0x%03X = 0x%02X  %s\n",
                req.addr, req.data, ok ? "OK" : "FAIL");
        }
    }
}
