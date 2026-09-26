#include "radio.h"

// ===============================
// Ra-02 SX1278 Pin Configuration
// ===============================

#define LORA_NSS   5
#define LORA_DIO0  26
#define LORA_RESET 14
#define LORA_DIO1  33

// SX1278 LoRa radio
SX1278 radio = new Module(
    LORA_NSS,
    LORA_DIO0,
    LORA_RESET,
    LORA_DIO1
);

// Buffer for complete secure packet
uint8_t txBuffer[sizeof(SecurePacket)];


// ===============================
// LoRa Initialization
// ===============================

void radioInit()
{
    Serial.println();
    Serial.println("Initializing Ra-02 SX1278...");

    int state = radio.begin(
        433.0,     // Frequency MHz
        125.0,     // Bandwidth kHz
        9,         // Spreading Factor
        7,         // Coding Rate 4/7
        0x12,      // Sync Word
        17,        // Output Power dBm
        8          // Preamble length
    );

    if (state == RADIOLIB_ERR_NONE)
    {
        Serial.println("Ra-02 SX1278 Initialized Successfully");
    }
    else
    {
        Serial.print("Ra-02 Initialization Failed, Code: ");
        Serial.println(state);

        while (true)
        {
            delay(1000);
        }
    }
}


// ===============================
// Convert SecurePacket to bytes
// ===============================

void serializePacket()
{
    memcpy(
        txBuffer,
        &txPacket,
        sizeof(SecurePacket)
    );

    Serial.println();
    Serial.println("Serialized LoRa Packet:");

    for (size_t i = 0; i < sizeof(SecurePacket); i++)
    {
        if (txBuffer[i] < 0x10)
            Serial.print("0");

        Serial.print(txBuffer[i], HEX);
        Serial.print(" ");
    }

    Serial.println();
}


// ===============================
// Send Secure Packet
// ===============================

void sendPacket()
{
    Serial.println();
    Serial.println("Sending Secure Packet through Ra-02...");

    int state = radio.transmit(
        txBuffer,
        sizeof(txBuffer)
    );

    if (state == RADIOLIB_ERR_NONE)
    {
        Serial.println("Packet Sent Successfully");
    }
    else
    {
        Serial.print("Packet Transmission Failed, Code: ");
        Serial.println(state);
    }
}
