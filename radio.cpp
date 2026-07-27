#include "radio.h"

RF24 radio(4,5);     // CE, CSN

uint8_t txBuffer[sizeof(SecurePacket)];

const byte address[6] = "V2V01";

void radioInit()
{
    radio.begin();

    radio.openWritingPipe(address);

    radio.setPALevel(RF24_PA_LOW);

    radio.stopListening();

    Serial.println("NRF24 Initialized");
}

void sendPacket()
{
    bool status = radio.write(txBuffer,sizeof(txBuffer));

    if(status)
    {
        Serial.println("Packet Sent Successfully");
    }
    else
    {
        Serial.println("Packet Transmission Failed");
    }
}

void serializePacket()
{
    memcpy(txBuffer,
           &txPacket,
           sizeof(SecurePacket));

    Serial.println();

    Serial.println("Serialized Packet");

    for(int i=0;i<sizeof(SecurePacket);i++)
    {
        if(txBuffer[i]<16)
            Serial.print("0");

        Serial.print(txBuffer[i],HEX);
        Serial.print(" ");
    }

    Serial.println();
}
