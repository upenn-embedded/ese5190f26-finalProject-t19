/*
 * How the whole program works:
 * Timer1 triggers an ADC conversion every 4 ms (250 Hz).
 * After each conversion, the ADC ISR only puts the result and its index into a ring buffer.
 * In the main while loop, pump_samples() takes the samples out one by one:
 *   1. take one sample out of the ring buffer
 *   2. if the index jumped (some samples were lost), send the samples collected so far right away
 *   3. add the sample to pend_val, which holds at most 10 samples
 *   4. call on_sample(v, idx): draw the sample on the LCD, and if a heart beat is found,
 *      send a BEAT frame, start the buzzer and update the numbers on the LCD
 *   5. once pend_val has 10 samples, send them as one SAMPLES frame
 * After that, if there was no beat for 3 s, the heart rate on the LCD changes to "--".
 * once_a_second() checks if 1 s has passed. If so, it reads the temperature, shows it on the LCD
 * and sends a STATUS frame.
 * Last, display_task() draws one small piece of the screen and buzzer_stop_if_due() turns the
 * buzzer off after 50 ms.
 */
#include "config.h"

#include <avr/interrupt.h>
#include <avr/io.h>

#include "buzzer.h"
#include "display.h"
#include "lib/ST7735.h"
#include "protocol.h"
#include "rpeak.h"
#include "sampler.h"
#include "tmp119.h"
#include "twi.h"
#include "uart.h"

static rpeak_beat_t beat;
static uint32_t last_beat_at;

static int16_t temp_centi;
static uint32_t last_second;

static void put_u16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void put_u32(uint8_t *p, uint32_t v) {
    put_u16(p, (uint16_t)v);
    put_u16(p + 2, (uint16_t)(v >> 16));
}

static void send_status(void) {
    uint8_t p[5];
    p[0] = EVE_PROTO_VERSION;  // version goes first so the web app can tell an old board apart
    p[1] = EVE_FW_MAJOR;
    p[2] = EVE_FW_MINOR;
    put_u16(&p[3], (uint16_t)temp_centi);
    proto_send(FT_STATUS, p, sizeof p);
}

static void send_beat(void) {
    uint8_t p[9];
    put_u32(&p[0], beat.r_index);
    put_u16(&p[4], beat.rr_ms);
    put_u16(&p[6], beat.bpm_x10);
    p[8] = beat.flags;
    proto_send(FT_BEAT, p, sizeof p);
}

static void send_samples(uint32_t first, const uint16_t *val, uint8_t n) {
    uint8_t payload[5 + 2 * EVE_SAMPLES_PER_FRAME];
    put_u32(payload, first);
    payload[4] = n;
    for (uint8_t k = 0; k < n; k++) {
        put_u16(&payload[5 + 2 * k], val[k]);
    }
    proto_send(FT_SAMPLES, payload, (uint8_t)(5 + 2 * n));
}

static void on_sample(uint16_t v, uint32_t idx) {
    display_push_sample(v);
    if (rpeak_push(v, idx, &beat)) {  // found a beat: send BEAT, beep, update the LCD
        send_beat();
        last_beat_at = idx;
        buzzer_start(idx);
        display_set_beat(beat.bpm_x10, beat.rr_ms, beat.flags);
    }
}

static void pump_samples(void) {
    static uint16_t pend_val[EVE_SAMPLES_PER_FRAME];
    static uint32_t pend_first;
    static uint8_t pend_n;

    while (1) {
        uint16_t v;
        uint32_t idx;
        if (!sampler_pop(&v, &idx)) {
            return;
        }
        if (pend_n > 0 && idx != pend_first + pend_n) {  // index jumped: send what we already have first
            send_samples(pend_first, pend_val, pend_n);
            pend_n = 0;
        }
        if (pend_n == 0) {
            pend_first = idx;
        }
        pend_val[pend_n++] = v;
        on_sample(v, idx);
        if (pend_n == EVE_SAMPLES_PER_FRAME) {
            send_samples(pend_first, pend_val, pend_n);
            pend_n = 0;
        }
    }
}

static void once_a_second(uint32_t now) {
    if (now - last_second < EVE_SAMPLE_RATE_HZ) {
        return;
    }
    last_second = now;
    temp_centi = tmp119_read_centi();
    display_set_temp(temp_centi);
    send_status();
}

int main(void) {
    lcd_init();
    display_init();
    twi_init();
    temp_centi = tmp119_read_centi();
    display_set_temp(temp_centi);
    buzzer_init();
    rpeak_init();
    uart_init();
    sampler_init();
    sei();

    static const uint8_t sync = 0x00;
    uart_write(&sync, 1);  // send one 0x00 first so the PC can sync to the first frame
    send_status();

    while (1) {
        pump_samples();

        uint32_t now = sampler_next_index();
        if (now - last_beat_at >= EVE_NO_BEAT_SAMPLES) {
            display_set_beat(0, 0, 0);  // show "--" (calling it again does not redraw anything)
        }
        once_a_second(now);
        display_task();
        buzzer_stop_if_due(now);
    }
}
