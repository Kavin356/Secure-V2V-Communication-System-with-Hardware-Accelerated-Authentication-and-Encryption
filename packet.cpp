#include "packet.h"

SecurePacket txPacket;

void createMessage()
{
    txPacket.vehicleID = VEHICLE_ID;

    memcpy(txPacket.message,"EMG_BRAKE_000001",16);

    txPacket.message[16] = '\0';

    txPacket.timestamp = millis();

    static uint32_t seq = SEQ_START;

    txPacket.sequence = seq++;

}

void printPacket()
{
    Serial.println("--------------------------------");

    Serial.print("Vehicle ID : ");
    Serial.println(txPacket.vehicleID);

    Serial.print("Message    : ");
    Serial.println(txPacket.message);

    Serial.print("Timestamp  : ");
    Serial.println(txPacket.timestamp);

    Serial.print("Sequence   : ");
    Serial.println(txPacket.sequence);

    Serial.println("--------------------------------");

    Serial.print("Cipher Text : ");

    for(int i=0;i<16;i++)
    {
        if(txPacket.cipherText[i]<16)
            Serial.print("0");

        Serial.print(txPacket.cipherText[i],HEX);
        Serial.print(" ");
    }

    Serial.println();

    Serial.println();

    Serial.print("HMAC : ");

    for(int i=0;i<32;i++)
    {
        if(txPacket.hmac[i] < 16)
            Serial.print("0");

        Serial.print(txPacket.hmac[i],HEX);
        Serial.print(" ");
    }

    Serial.println();
}

