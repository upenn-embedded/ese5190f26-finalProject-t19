#ifndef EVE_BUZZER_H
#define EVE_BUZZER_H

#include <stdint.h>

void buzzer_init(void);

void buzzer_start(uint32_t now);

void buzzer_stop_if_due(uint32_t now);

#endif
