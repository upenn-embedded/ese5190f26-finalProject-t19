#include "protocol.h"
#include "uart.h"

/* CRC-16/CCITT-FALSE: poly 0x1021, init 0xFFFF, no reflection. "123456789" → 0x29B1. */
uint16_t crc16_ccitt(const uint8_t *data, uint8_t len) {
    uint16_t crc = 0xFFFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t b = 0; b < 8; b++) {
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
        }
    }
    return crc;
}

uint8_t cobs_encode(const uint8_t *in, uint8_t len, uint8_t *out) {
    uint8_t code_idx = 0;
    uint8_t code = 1;
    uint8_t o = 1;
    for (uint8_t i = 0; i < len; i++) {
        if (in[i] == 0) {
            out[code_idx] = code;
            code_idx = o++;
            code = 1;
        } else {
            out[o++] = in[i];
            code++;
            if (code == 0xFF) {
                out[code_idx] = code;
                code_idx = o++;
                code = 1;
            }
        }
    }
    out[code_idx] = code;
    return o;
}

static uint8_t tx_seq;

bool proto_send(uint8_t type, const uint8_t *payload, uint8_t len) {
    uint8_t body[PROTO_MAX_BODY];
    uint8_t wire[PROTO_MAX_WIRE];
    if ((uint16_t)len + 4u > PROTO_MAX_BODY) {
        return false;
    }
    body[0] = type;
    body[1] = tx_seq;
    for (uint8_t i = 0; i < len; i++) {
        body[2 + i] = payload[i];
    }
    uint16_t crc = crc16_ccitt(body, (uint8_t)(2 + len));
    body[2 + len] = (uint8_t)(crc & 0xFF);
    body[3 + len] = (uint8_t)(crc >> 8);

    uint8_t n = cobs_encode(body, (uint8_t)(4 + len), wire);
    wire[n++] = 0x00;
    if (!uart_write(wire, n)) {
        return false;
    }
    tx_seq++;
    return true;
}
