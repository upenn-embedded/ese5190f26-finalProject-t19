#include "config.h"
#include "sampler.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

/* Timer1 CTC: 16 MHz / 64 = 250 kHz tick; TOP = 999 → 250 Hz. */
#define T1_TOP ((F_CPU / 64UL / EVE_SAMPLE_RATE_HZ) - 1UL)

#define RING 64u /* 256 ms of headroom at 250 S/s; power of two */

static volatile uint16_t ring_val[RING];
static volatile uint32_t ring_idx[RING];
static volatile uint8_t head; /* written by ISR */
static volatile uint8_t tail; /* written by main */
static volatile uint32_t next_index;

void sampler_init(void) {
    EVE_DEBUG_DDR |= (1 << EVE_DEBUG_BIT);

    /* ADC: AVcc reference, channel ADC0 (PC0), clock 16 MHz / 128 = 125 kHz (13 cycles ≈ 104 µs). */
    PRR0 &= ~(1 << PRADC);
    ADMUX = (1 << REFS0);
    DIDR0 = (1 << ADC0D); /* disable the digital input buffer on PC0 */
    ADCSRB = (1 << ADTS2) | (1 << ADTS0); /* auto-trigger source: Timer1 compare match B */
    ADCSRA = (1 << ADEN) | (1 << ADATE) | (1 << ADIE) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    /* Timer1: CTC on OCR1A; compare B at the same count raises the ADC trigger. */
    PRR0 &= ~(1 << PRTIM1);
    TCCR1A = 0;
    OCR1A = (uint16_t)T1_TOP;
    OCR1B = (uint16_t)T1_TOP;
    TCNT1 = 0;
    TIFR1 = (1 << OCF1B);
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10); /* CTC, prescaler 64 */
}

ISR(ADC_vect) {
    uint16_t v = ADC;
    /* The trigger is the rising edge of OCF1B; clear it so the next compare match can fire again. */
    TIFR1 = (1 << OCF1B);
    EVE_DEBUG_PIN = (1 << EVE_DEBUG_BIT); /* writing PINx toggles the pin */

    if ((uint8_t)(head - tail) < RING) {
        ring_val[head % RING] = v;
        ring_idx[head % RING] = next_index;
        head++;
    }
    /* Ring full: this sample is lost, but the index still advances, so the host sees the gap. */
    next_index++;
}

bool sampler_pop(uint16_t *value, uint32_t *index) {
    if (head == tail) {
        return false;
    }
    uint8_t slot = tail % RING;
    *value = ring_val[slot];
    *index = ring_idx[slot];
    tail++;
    return true;
}

uint8_t sampler_available(void) {
    return (uint8_t)(head - tail);
}

uint32_t sampler_next_index(void) {
    uint32_t n;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { n = next_index; }
    return n;
}
