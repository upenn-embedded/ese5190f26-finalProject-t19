#ifndef EVE_SAMPLER_H
#define EVE_SAMPLER_H

#include <stdbool.h>
#include <stdint.h>

void sampler_init(void);

bool sampler_pop(uint16_t *value, uint32_t *index);

uint32_t sampler_next_index(void);

#endif
