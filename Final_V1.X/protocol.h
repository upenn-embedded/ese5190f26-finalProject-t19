#ifndef EVE_PROTOCOL_H
#define EVE_PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

/* Frame types (board → PC only) — keep in sync with docs/protocol.md and ECG_FE/src/protocol/frames.ts */
#define FT_SAMPLES 0x01
#define FT_BEAT 0x02 /* reserved */
#define FT_TEMP 0x03 /* reserved */
#define FT_STATUS 0x04

/* STATUS.flags (bit 0 and bit 4 are unused) */
#define ST_TEMP_ON (1u << 1)
#define ST_LEADS_OFF (1u << 2)
#define ST_ALARM (1u << 3)

#define PROTO_MAX_BODY 64u
#define PROTO_MAX_WIRE (PROTO_MAX_BODY + 3u) /* COBS overhead + 0x00 */

uint16_t crc16_ccitt(const uint8_t *data, uint8_t len);

/* COBS-encodes `len` bytes into `out` (room for len + 1 + len/254); returns encoded length. */
uint8_t cobs_encode(const uint8_t *in, uint8_t len, uint8_t *out);

/* Builds type|seq|payload|crc, COBS-encodes, appends 0x00 and queues it on the UART.
   Returns false (nothing sent, seq not consumed) if the TX buffer lacks room. */
bool proto_send(uint8_t type, const uint8_t *payload, uint8_t len);

/* Bytes the largest frame of this payload size occupies on the wire. */
#define PROTO_WIRE_SIZE(payload_len) ((uint16_t)(payload_len) + 4u + 2u + 1u)

#endif
