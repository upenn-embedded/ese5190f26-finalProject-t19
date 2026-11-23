#ifndef EVE_RPEAK_H
#define EVE_RPEAK_H

#include <stdbool.h>
#include <stdint.h>

#define BEAT_IRREGULAR (1u << 0)
#define BEAT_TACHY (1u << 1)
#define BEAT_BRADY (1u << 2)

typedef struct {
    uint32_t r_index;
    uint16_t rr_ms;
    uint16_t bpm_x10;
    uint8_t flags;
} rpeak_beat_t;

void rpeak_init(void);

bool rpeak_push(uint16_t value, uint32_t index, rpeak_beat_t *beat);

#endif
