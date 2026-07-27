#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// Vehicle Information
#define VEHICLE_ID      101

// Message Length
#define MESSAGE_SIZE    32

// AES
#define AES_KEY_SIZE    16

// HMAC
#define HMAC_SIZE       32

// Timestamp
#define TIMESTAMP_SIZE  4

// Sequence Number
#define SEQ_START       1

// Secret Key (16 Bytes)
const uint8_t SECRET_KEY[16] =
{
    '1','2','3','4',
    '5','6','7','8',
    '9','A','B','C',
    'D','E','F','G'
};

#endif