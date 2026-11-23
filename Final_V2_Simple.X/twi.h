#ifndef EVE_TWI_H
#define EVE_TWI_H

#include <stdbool.h>
#include <stdint.h>

void twi_init(void);

bool twi_read_regs(uint8_t addr, uint8_t reg, uint8_t *out, uint8_t n);

#endif
