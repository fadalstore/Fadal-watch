#ifndef FADAL_UEFI_TLS_FOUNDATION_H
#define FADAL_UEFI_TLS_FOUNDATION_H

#include "net.h"

typedef struct {
    fadal_net_u32 state[8];
    fadal_net_u8 block[64];
    fadal_net_u32 block_length;
    fadal_net_u32 total_low;
    fadal_net_u32 total_high;
} fadal_sha256_context;

void fadal_sha256_init(fadal_sha256_context *context);
void fadal_sha256_update(fadal_sha256_context *context,
                         const fadal_net_u8 *data, fadal_net_u32 length);
void fadal_sha256_final(fadal_sha256_context *context, fadal_net_u8 digest[32]);
void fadal_hmac_sha256(const fadal_net_u8 *key, fadal_net_u32 key_length,
                       const fadal_net_u8 *message, fadal_net_u32 message_length,
                       fadal_net_u8 digest[32]);

/* Returns 0 on success; non-zero on invalid length or output overflow. */
fadal_net_u32 fadal_hkdf_sha256_extract(const fadal_net_u8 *salt,
                                        fadal_net_u32 salt_length,
                                        const fadal_net_u8 *ikm,
                                        fadal_net_u32 ikm_length,
                                        fadal_net_u8 prk[32]);
fadal_net_u32 fadal_hkdf_sha256_expand(const fadal_net_u8 prk[32],
                                       const fadal_net_u8 *info,
                                       fadal_net_u32 info_length,
                                       fadal_net_u8 *output,
                                       fadal_net_u32 output_length);

#endif
