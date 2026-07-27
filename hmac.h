#ifndef HMAC_MODULE_H
#define HMAC_MODULE_H

#include <Arduino.h>
#include "packet.h"
#include "mbedtls/md.h"

void generateHMAC();

#endif