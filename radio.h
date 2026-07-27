#ifndef RADIO_H
#define RADIO_H

#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include "packet.h"

void radioInit();
void sendPacket();

#endif