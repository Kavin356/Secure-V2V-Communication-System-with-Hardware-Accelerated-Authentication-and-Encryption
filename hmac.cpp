#include "hmac.h"

void generateHMAC()
{
    const mbedtls_md_info_t *info;

    info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

    mbedtls_md_hmac(
        info,
        SECRET_KEY,
        16,
        txPacket.cipherText,
        16,
        txPacket.hmac);
}