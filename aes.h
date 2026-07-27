#ifndef AES_MODULE_H
#define AES_MODULE_H

#include <Arduino.h>
#include "packet.h"
#include "mbedtls/aes.h"

void aesEncrypt();
void aesDecrypt();

#endif