#include "config.h"
#include "uart.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

/* Datasheet §24.4, double speed (U2X0 = 1): UBRR = F_CPU / (8 * baud) - 1, rounded.
   16 MHz, 38400 → 51 (38461.5 baud, +0.16 %). */
#define UBRR_VALUE ((F_CPU + 4UL * EVE_BAUD) / (8UL * EVE_BAUD) - 1UL)

#define TX_SIZE 256u /* uint8_t indices wrap at 256 for free */

static volatile uint8_t tx_buf[TX_SIZE];
static volatile uint8_t tx_head; /* written by main */
static volatile uint8_t tx_tail; /* written by ISR */

void uart_init(void) {
    UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
    UBRR0L = (uint8_t)UBRR_VALUE;
    UCSR0A = (1 << U2X0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); /* async, 8N1 */
    UCSR0B = (1 << TXEN0); /* transmitter only */
}

uint16_t uart_tx_free(void) {
    uint8_t used;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { used = (uint8_t)(tx_head - tx_tail); }
    return (uint16_t)(TX_SIZE - 1u - used);
}

bool uart_write(const uint8_t *data, uint16_t n) {
    if (n > uart_tx_free()) {
        return false;
    }
    for (uint16_t i = 0; i < n; i++) {
        tx_buf[tx_head] = data[i];
        tx_head++; /* single-byte store: atomic w.r.t. the ISR */
    }
    UCSR0B |= (1 << UDRIE0); /* (re)start the transmitter interrupt */
    return true;
}

ISR(USART0_UDRE_vect) {
    if (tx_tail == tx_head) {
        UCSR0B &= ~(1 << UDRIE0); /* nothing left: stop until the next write */
        return;
    }
    UDR0 = tx_buf[tx_tail];
    tx_tail++;
}
