#include "config.h"
#include "uart.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

#define UBRR_VALUE (F_CPU / (8UL * EVE_BAUD) - 1UL)

#define TX_SIZE 256u

static volatile uint8_t tx_buf[TX_SIZE];
static volatile uint8_t tx_head;
static volatile uint8_t tx_tail;

void uart_init(void) {
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0A = (1 << U2X0);  // double speed mode, UBRR = 51 for 38400 baud
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
    UCSR0B = (1 << TXEN0);  // TX only, we never receive anything
}

static uint8_t uart_tx_free(void) {
    uint8_t used;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { used = (uint8_t)(tx_head - tx_tail); }
    return (uint8_t)(TX_SIZE - 1u - used);
}

void uart_write(const uint8_t *data, uint8_t n) {
    if (n > uart_tx_free()) {
        return;  // not enough space, skip the whole frame
    }
    for (uint8_t i = 0; i < n; i++) {
        tx_buf[tx_head] = data[i];
        tx_head++;
    }
    UCSR0B |= (1 << UDRIE0);  // turn on the UDRE interrupt, it sends the bytes out
}

ISR(USART0_UDRE_vect) {
    if (tx_tail == tx_head) {
        UCSR0B &= ~(1 << UDRIE0);
        return;
    }
    UDR0 = tx_buf[tx_tail];
    tx_tail++;
}
