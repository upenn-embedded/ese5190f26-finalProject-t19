#include "config.h"
#include "twi.h"

#include <avr/io.h>

#define TWI_HZ 400000UL
#define TWBR_VALUE ((F_CPU / TWI_HZ - 16UL) / 2UL)  // (16 MHz / 400 kHz - 16) / 2 = 12

// status codes in TWSR0 (top 5 bits) after each step, master mode, from the datasheet
#define TW_START 0x08         // START was sent
#define TW_REP_START 0x10     // repeated START was sent
#define TW_MT_SLA_ACK 0x18    // sent address + write, sensor answered ACK
#define TW_MT_DATA_ACK 0x28   // sent a data byte (the register number), got ACK
#define TW_MR_SLA_ACK 0x40    // sent address + read, sensor answered ACK
#define TW_MR_DATA_ACK 0x50   // got a byte and we sent ACK, more bytes to come
#define TW_MR_DATA_NACK 0x58  // got the last byte and we sent NACK

#define TWI_TIMEOUT 4000u

void twi_init(void) {
    PRR0 &= ~(1 << PRTWI0);
    TWSR0 = 0;
    TWBR0 = (uint8_t)TWBR_VALUE;
    TWCR0 = (1 << TWEN);
}

static uint8_t step(uint8_t twcr) {
    TWCR0 = twcr | (1 << TWINT) | (1 << TWEN);
    for (uint16_t t = 0; t < TWI_TIMEOUT; t++) {  // give up after a while instead of hanging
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

bool twi_read(uint8_t addr, uint8_t reg, uint8_t *out, uint8_t n) {
    bool ok = false;
    uint8_t s = 0;
    if ((s = step(1 << TWSTA)) != TW_START) goto done;
    TWDR0 = (uint8_t)(addr << 1);
    if ((s = step(0)) != TW_MT_SLA_ACK) goto done;
    TWDR0 = reg;
    if ((s = step(0)) != TW_MT_DATA_ACK) goto done;
    if ((s = step(1 << TWSTA)) != TW_REP_START) goto done;  // repeated start, then switch to reading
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
