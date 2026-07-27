#ifndef PACKET_H
#define PACKET_H

#include "config.h"

typedef struct __attribute__((packed))
{
    uint16_t vehicleID;

    char message[17];

    uint8_t cipherText[32];

    uint8_t hmac[32];

    uint32_t timestamp;

    uint32_t sequence;

} SecurePacket;

extern SecurePacket txPacket;

void createMessage();
void printPacket();

#endif