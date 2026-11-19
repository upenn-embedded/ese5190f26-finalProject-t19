/*
 * EVE test firmware for the host bring-up (ESE 5190 final project).
 *
 *   PC0/ADC0 ← signal generator (33521A CARDIAC.arb, 1.0–2.0 V) through 1 kΩ
 *   PB5      → toggles every sample (scope: 125 Hz square wave = 250 S/s)
 *   USART0   → PC (transmit only), 38400 8N1, protocol v3 (one-way): ../docs/protocol.md
 *
 * Build: see README.md.
 */
#include "config.h"

#include <avr/interrupt.h>
#include <avr/io.h>

#include "protocol.h"
#include "sampler.h"
#include "uart.h"

static uint32_t last_status_index;

static void put_u16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void put_u32(uint8_t *p, uint32_t v) {
    put_u16(p, (uint16_t)v);
    put_u16(p + 2, (uint16_t)(v >> 16));
}

/* Once a second; also how the board identifies itself (firmware and protocol version). */
static bool send_status(void) {
    uint8_t p[10];
    p[0] = EVE_PROTO_VERSION;
    p[1] = 0; /* flags: no temperature / leads-off / alarm yet */
    put_u16(&p[2], EVE_SAMPLE_RATE_HZ);
    put_u32(&p[4], sampler_next_index());
    p[8] = EVE_FW_MAJOR;
    p[9] = EVE_FW_MINOR;
    return proto_send(FT_STATUS, p, sizeof p);
}

/*
 * Sends up to EVE_SAMPLES_PER_FRAME queued samples as one SAMPLES frame. A frame only ever holds
 * consecutive indices: if the ring overflowed, the gap shows up as a jump in firstIndex on the host.
 */
static void pump_samples(void) {
    static uint16_t pend_val[EVE_SAMPLES_PER_FRAME];
    static uint32_t pend_first;
    static uint8_t pend_n;

    while (1) {
        uint16_t v;
        uint32_t idx;
        if (pend_n < EVE_SAMPLES_PER_FRAME) {
            if (!sampler_pop(&v, &idx)) {
                return; /* wait for more samples */
            }
            if (pend_n > 0 && idx != pend_first + pend_n) {
                /* discontinuity: flush what we have first, then start a new run with this sample */
                uint8_t payload[5 + 2 * EVE_SAMPLES_PER_FRAME];
                put_u32(payload, pend_first);
                payload[4] = pend_n;
                for (uint8_t k = 0; k < pend_n; k++) {
                    put_u16(&payload[5 + 2 * k], pend_val[k]);
                }
                while (!proto_send(FT_SAMPLES, payload, (uint8_t)(5 + 2 * pend_n))) {
                }
                pend_n = 0;
            }
            if (pend_n == 0) {
                pend_first = idx;
            }
            pend_val[pend_n++] = v;
            continue;
        }

        uint8_t payload[5 + 2 * EVE_SAMPLES_PER_FRAME];
        put_u32(payload, pend_first);
        payload[4] = pend_n;
        for (uint8_t k = 0; k < pend_n; k++) {
            put_u16(&payload[5 + 2 * k], pend_val[k]);
        }
        if (!proto_send(FT_SAMPLES, payload, (uint8_t)(5 + 2 * pend_n))) {
            return; /* UART busy: keep the frame pending, the ring buffers new samples meanwhile */
        }
        pend_n = 0;
    }
}

int main(void) {
    uart_init();
    sampler_init();
    sei();

    static const uint8_t sync = 0x00; /* lets the host decoder sync before frame #1 */
    uart_write(&sync, 1);
    send_status();

    while (1) {
        pump_samples();

        uint32_t now = sampler_next_index();
        if (now - last_status_index >= EVE_SAMPLE_RATE_HZ) {
            if (send_status()) {
                last_status_index = now;
            }
        }
    }
}
