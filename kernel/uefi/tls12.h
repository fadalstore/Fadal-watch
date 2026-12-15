#ifndef FADAL_UEFI_TLS12_H
#define FADAL_UEFI_TLS12_H

#include "net.h"

/* TLS 1.2 PRF using the SHA-256 cipher-suite hash. */
fadal_net_u32 fadal_tls12_prf_sha256(
    const fadal_net_u8 *secret, fadal_net_u32 secret_length,
    const fadal_net_u8 *label, fadal_net_u32 label_length,
    const fadal_net_u8 *seed, fadal_net_u32 seed_length,
    fadal_net_u8 *output, fadal_net_u32 output_length);

/* TLS 1.2 Finished verify_data: PRF(master_secret, label, transcript_hash, 12). */
fadal_net_u32 fadal_tls12_finished_sha256(
    const fadal_net_u8 master_secret[48], const char *label,
    const fadal_net_u8 transcript_hash[32], fadal_net_u8 verify_data[12]);

#endif
