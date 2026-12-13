#ifndef FADAL_UEFI_RSA2048_H
#define FADAL_UEFI_RSA2048_H

#include "net.h"

typedef struct {
    fadal_net_u32 modulus[64];
    fadal_net_u32 valid;
} fadal_rsa2048_public_key;

/* Only RSA-2048 with public exponent 65537 is accepted in P2.48. */
fadal_net_u32 fadal_rsa2048_public_key_init(
    fadal_rsa2048_public_key *key,
    const fadal_net_u8 modulus[256],
    fadal_net_u32 exponent);

/* Returns zero only when the exact SHA-256 PKCS#1 v1.5 signature is valid. */
fadal_net_u32 fadal_rsa2048_verify_sha256(
    const fadal_rsa2048_public_key *key,
    const fadal_net_u8 signature[256],
    const fadal_net_u8 digest[32]);

#endif
