#ifndef EVE_UART_H
#define EVE_UART_H

#include <stdbool.h>
#include <stdint.h>

/* USART0 in asynchronous (UART) mode, 8N1, U2X, transmit only: interrupt-driven TX ring buffer.
   Never blocks. The protocol is one-way, so the receiver is left disabled. */
void uart_init(void);

/* Free space in the TX ring (bytes). */
uint16_t uart_tx_free(void);

/* Queues n bytes if they all fit; returns false (and queues nothing) otherwise. */
bool uart_write(const uint8_t *data, uint16_t n);

#endif
