#include "aes.h"

mbedtls_aes_context aes;

// 16-byte IV
uint8_t iv[16] =
{
    0x01,0x02,0x03,0x04,
    0x05,0x06,0x07,0x08,
    0x09,0x0A,0x0B,0x0C,
    0x0D,0x0E,0x0F,0x10
};

void aesEncrypt()
{
    uint8_t input[16] = {0};

    memcpy(input, txPacket.message, 16);

    mbedtls_aes_init(&aes);

    mbedtls_aes_setkey_enc(&aes, SECRET_KEY,128);

    uint8_t iv_copy[16];

    memcpy(iv_copy, iv,16);

    mbedtls_aes_crypt_cbc(
        &aes,
        MBEDTLS_AES_ENCRYPT,
        16,
        iv_copy,
        input,
        txPacket.cipherText);

    mbedtls_aes_free(&aes);
}

void aesDecrypt()
{
    uint8_t output[16];

    uint8_t iv_copy[16];

    memcpy(iv_copy, iv,16);

    mbedtls_aes_init(&aes);

    mbedtls_aes_setkey_dec(&aes, SECRET_KEY,128);

    mbedtls_aes_crypt_cbc(
        &aes,
        MBEDTLS_AES_DECRYPT,
        16,
        iv_copy,
        txPacket.cipherText,
        output);

    Serial.println();

    Serial.println("Decrypted Message:");

    for(int i=0;i<16;i++)
        Serial.print((char)output[i]);

    Serial.println();

    mbedtls_aes_free(&aes);
}