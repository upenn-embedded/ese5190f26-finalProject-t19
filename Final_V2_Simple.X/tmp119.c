#include "tmp119.h"

#include <stdbool.h>

#include "twi.h"

#define TMP119_ADDR 0x48u
#define REG_TEMP 0x00u
#define TEMP_RESET 0x8000

static bool read16(uint8_t reg, uint16_t *v) {
    uint8_t b[2];
    if (!twi_read(TMP119_ADDR, reg, b, 2)) {
        return false;
    }
    *v = (uint16_t)((uint16_t)b[0] << 8 | b[1]);
    return true;
}

int16_t tmp119_read_centi(void) {
    static int16_t last;
    uint16_t raw;
    if (read16(REG_TEMP, &raw) && raw != (uint16_t)TEMP_RESET) {
        last = (int16_t)((int32_t)(int16_t)raw * 100 / 128);  // 1 LSB = 1/128 degC, we keep it as degC x 100
    }
    return last;  // if the read failed, just keep the old value
}
