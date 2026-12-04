#include "config.h"
#include "buzzer.h"

#include <avr/io.h>

#define BUZZ_OCR2A 99u
#define BEEP_SAMPLES ((uint32_t)EVE_BEEP_MS * EVE_SAMPLE_RATE_HZ / 1000u)

static uint32_t stop_at;

void buzzer_init(void) {
    PRR0 &= ~(1 << PRTIM2);
    DDRD |= (1 << DDD3);
    PORTD &= ~(1 << PORTD3);
    TCCR2A = (1 << WGM21);  // CTC mode
    OCR2A = BUZZ_OCR2A;
    OCR2B = 0;
    TCCR2B = (1 << CS21) | (1 << CS20);  // 16 MHz / 32 / (2 * 100) = 2.5 kHz square wave on PD3
}

void buzzer_start(uint32_t now) {
    TCCR2A |= (1 << COM2B0);  // connect OC2B to the pin, buzzer starts
    stop_at = now + BEEP_SAMPLES;
}

void buzzer_stop_if_due(uint32_t now) {
    if ((int32_t)(now - stop_at) >= 0) {  // time is up, turn it off (clearing it again later does nothing)
        TCCR2A &= ~(1 << COM2B0);
    }
}
