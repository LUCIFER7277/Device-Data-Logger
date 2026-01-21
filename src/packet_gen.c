#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "packet_format.h"

static void write_packet(FILE *fp, uint8_t msgType, const uint8_t *payload, uint8_t length) {
    uint8_t checksum = calc_checksum(msgType, length, payload);

    fputc(PACKET_HEADER_1, fp);
    fputc(PACKET_HEADER_2, fp);
    fputc(msgType, fp);
    fputc(length, fp);

    for (uint8_t i = 0; i < length; i++) {
        fputc(payload[i], fp);
    }

    fputc(checksum, fp);
}

int main() {
    srand((unsigned)time(NULL));

    FILE *fp = fopen("output/packets.bin", "wb");
    if (!fp) {
        printf("❌ Failed to open output/packets.bin\n");
        return 1;
    }

    for (int i = 0; i < 20; i++) {
        uint8_t msgType = (uint8_t)(1 + rand() % 3); // 1,2,3
        uint8_t length = (uint8_t)(5 + rand() % 6);  // 5..10

        uint8_t payload[16];
        for (uint8_t j = 0; j < length; j++) {
            payload[j] = (uint8_t)(rand() % 256);
        }

        write_packet(fp, msgType, payload, length);
    }

    fclose(fp);
    printf("✅ Generated packets: output/packets.bin\n");
    return 0;
}
