#include "config.h"
#include "twi.h"

#include <avr/io.h>

#define TWI_HZ 400000UL
#define TWBR_VALUE ((F_CPU / TWI_HZ - 16UL) / 2UL)  // (16 MHz / 400 kHz - 16) / 2 = 12

#define TW_START 0x08
#define TW_REP_START 0x10
#define TW_MT_SLA_ACK 0x18
#define TW_MT_DATA_ACK 0x28
#define TW_MR_SLA_ACK 0x40
#define TW_MR_DATA_ACK 0x50
#define TW_MR_DATA_NACK 0x58

#define TWI_TIMEOUT 4000u

void twi_init(void) {
    PRR0 &= ~(1 << PRTWI0);
    TWSR0 = 0;
    TWBR0 = (uint8_t)TWBR_VALUE;
    TWCR0 = (1 << TWEN);
}

static uint8_t step(uint8_t twcr) {
    TWCR0 = twcr | (1 << TWINT) | (1 << TWEN);
    for (uint16_t t = 0; t < TWI_TIMEOUT; t++) {  // never wait forever on a missing sensor
        if (TWCR0 & (1 << TWINT)) {
            return TWSR0 & 0xF8;
        }
    }
    return 0;
}

static void stop(void) {
    TWCR0 = (1 << TWINT) | (1 << TWEN) | (1 << TWSTO);
}

static void reset_module(void) {
    TWCR0 = 0;
    TWCR0 = (1 << TWEN);
}

bool twi_read_regs(uint8_t addr, uint8_t reg, uint8_t *out, uint8_t n) {
    bool ok = false;
    uint8_t s = 0;
    if ((s = step(1 << TWSTA)) != TW_START) goto done;
    TWDR0 = (uint8_t)(addr << 1);
    if ((s = step(0)) != TW_MT_SLA_ACK) goto done;
    TWDR0 = reg;
    if ((s = step(0)) != TW_MT_DATA_ACK) goto done;
    if ((s = step(1 << TWSTA)) != TW_REP_START) goto done;  // repeated start, then read
    TWDR0 = (uint8_t)((addr << 1) | 1u);
    if ((s = step(0)) != TW_MR_SLA_ACK) goto done;
    for (uint8_t i = 0; i < n; i++) {
        bool last = (i + 1u == n);
        if ((s = step(last ? 0 : (1 << TWEA))) != (last ? TW_MR_DATA_NACK : TW_MR_DATA_ACK)) goto done;
        out[i] = TWDR0;
    }
    ok = true;
done:
    if (s == 0) {
        reset_module();
    } else {
        stop();
    }
    return ok;
}
