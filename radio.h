#ifndef RADIO_H
#define RADIO_H

#include <Arduino.h>
#include <SPI.h>
#include <RadioLib.h>
#include "packet.h"

void radioInit();
void sendPacket();
void serializePacket();

#endif
