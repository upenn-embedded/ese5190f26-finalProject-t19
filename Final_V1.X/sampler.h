#ifndef EVE_SAMPLER_H
#define EVE_SAMPLER_H

#include <stdbool.h>
#include <stdint.h>

/*
 * 250 S/s on ADC0 (PC0), hardware-timed: Timer1 compare match B triggers each conversion, so the
 * sample interval has no software jitter. Samples queue in a ring buffer with their sample index.
 */
void sampler_init(void);

/* Pops the oldest sample; returns false if the ring is empty. */
bool sampler_pop(uint16_t *value, uint32_t *index);

/* Samples waiting in the ring. */
uint8_t sampler_available(void);

/* Index the next sample will get. */
uint32_t sampler_next_index(void);

#endif
