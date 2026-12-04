#include "config.h"
#include "sampler.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

#define T1_TOP ((F_CPU / 64UL / EVE_SAMPLE_RATE_HZ) - 1UL)  // 16 MHz / 64 / 250 - 1 = 999

#define RING 64u

static volatile uint16_t ring_val[RING];
static volatile uint32_t ring_idx[RING];
static volatile uint8_t head;
static volatile uint8_t tail;
static volatile uint32_t next_index;

void sampler_init(void) {
    PRR0 &= ~(1 << PRADC);
    ADMUX = (1 << REFS0);
    DIDR0 = (1 << ADC0D);
    ADCSRB = (1 << ADTS2) | (1 << ADTS0);  // Timer1 compare B starts the ADC
    ADCSRA = (1 << ADEN) | (1 << ADATE) | (1 << ADIE) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    PRR0 &= ~(1 << PRTIM1);
    TCCR1A = 0;
    OCR1A = (uint16_t)T1_TOP;
    OCR1B = (uint16_t)T1_TOP;
    TCNT1 = 0;
    TIFR1 = (1 << OCF1B);
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);  // CTC mode, clk/64, sampling starts here
}

ISR(ADC_vect) {
    uint16_t v = ADC;
    TIFR1 = (1 << OCF1B);  // clear OCF1B by hand, otherwise the ADC only triggers once

    if ((uint8_t)(head - tail) < RING) {
        ring_val[head % RING] = v;
        ring_idx[head % RING] = next_index;
        head++;
    }
    next_index++;  // still +1 when the ring is full, so a lost sample shows up as a gap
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

uint32_t sampler_next_index(void) {
    uint32_t n;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { n = next_index; }
    return n;
}
