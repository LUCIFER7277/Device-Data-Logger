#ifndef PACKET_FORMAT_H
#define PACKET_FORMAT_H

#include <stdint.h>

#define PACKET_HEADER_1 0xAA
#define PACKET_HEADER_2 0x55

// Packet Format:
// [0]  Header1 (0xAA)
// [1]  Header2 (0x55)
// [2]  MsgType
// [3]  Length (N)
// [4..(4+N-1)] Payload bytes
// [last] Checksum (XOR of MsgType, Length, Payload)

static inline uint8_t calc_checksum(uint8_t msgType, uint8_t length, const uint8_t *payload) {
    uint8_t cs = 0;
    cs ^= msgType;
    cs ^= length;
    for (uint8_t i = 0; i < length; i++) cs ^= payload[i];
    return cs;
}

#endif
