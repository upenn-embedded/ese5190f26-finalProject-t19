#ifndef EVE_UART_H
#define EVE_UART_H

#include <stdint.h>

void uart_init(void);

void uart_write(const uint8_t *data, uint16_t n);

#endif
