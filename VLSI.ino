#include "config.h"
#include "packet.h"
#include "aes.h"
#include "hmac.h"
#include "radio.h"

void setup()
{
    Serial.begin(115200);

    delay(2000);

    Serial.println();
    Serial.println("====================================");
    Serial.println("Secure V2V Communication System");
    Serial.println("ESP32 Vehicle A");
    Serial.println("====================================");

    radioInit();

    createMessage();

    aesEncrypt();

    generateHMAC();

    printPacket();

    serializePacket();

    sendPacket();

    aesDecrypt();
    }

void loop()
{

}