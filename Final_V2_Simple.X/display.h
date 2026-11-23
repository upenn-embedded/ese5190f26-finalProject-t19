#ifndef EVE_DISPLAY_H
#define EVE_DISPLAY_H

#include <stdint.h>

void display_init(void);

void display_push_sample(uint16_t value);

void display_set_beat(uint16_t bpm_x10, uint16_t rr_ms, uint8_t flags);

void display_set_temp(int16_t centi_c);

void display_task(void);

#endif
