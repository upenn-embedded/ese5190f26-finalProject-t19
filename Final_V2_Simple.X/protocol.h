#ifndef EVE_PROTOCOL_H
#define EVE_PROTOCOL_H

#include <stdint.h>

#define FT_SAMPLES 0x01
#define FT_BEAT 0x02
#define FT_STATUS 0x04  // sent once per second: version info + temperature

#define PROTO_MAX_BODY 29u  // our biggest frame is SAMPLES (29 bytes)
#define PROTO_MAX_WIRE (PROTO_MAX_BODY + 2u)

uint16_t crc_calc(const uint8_t *data, uint8_t len);

uint8_t cobs_encode(const uint8_t *in, uint8_t len, uint8_t *out);  // only works for len < 254, our frames are much shorter

void proto_send(uint8_t type, const uint8_t *payload, uint8_t len);

#endif
