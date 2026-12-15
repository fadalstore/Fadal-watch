#include "tls12.h"
#include "tls_foundation.h"

#define FADAL_TLS12_MAX_SEED 256u
#define FADAL_TLS12_MAX_OUTPUT 4096u

static void tls12_copy(fadal_net_u8 *dst, const fadal_net_u8 *src,
                       fadal_net_u32 length)
{
    fadal_net_u32 i;
    for (i = 0; i < length; ++i) {
        dst[i] = src[i];
    }
}

fadal_net_u32 fadal_tls12_prf_sha256(
    const fadal_net_u8 *secret, fadal_net_u32 secret_length,
    const fadal_net_u8 *label, fadal_net_u32 label_length,
    const fadal_net_u8 *seed, fadal_net_u32 seed_length,
    fadal_net_u8 *output, fadal_net_u32 output_length)
{
    fadal_net_u8 label_seed[FADAL_TLS12_MAX_SEED];
    fadal_net_u8 a[32];
    fadal_net_u8 next_a[32];
    fadal_net_u8 input[32 + FADAL_TLS12_MAX_SEED];
    fadal_net_u8 block[32];
    fadal_net_u32 label_seed_length;
    fadal_net_u32 produced = 0;
    fadal_net_u32 take;

    if (secret == 0 || output == 0 ||
        (label_length != 0 && label == 0) ||
        (seed_length != 0 && seed == 0) ||
        label_length > FADAL_TLS12_MAX_SEED ||
        seed_length > FADAL_TLS12_MAX_SEED - label_length ||
        output_length > FADAL_TLS12_MAX_OUTPUT) {
        return 1;
    }

    label_seed_length = label_length + seed_length;
    tls12_copy(label_seed, label, label_length);
    tls12_copy(label_seed + label_length, seed, seed_length);

    /* A(0) = label || seed; A(i) = HMAC(secret, A(i-1)). */
    fadal_hmac_sha256(secret, secret_length, label_seed, label_seed_length, a);
    while (produced < output_length) {
        tls12_copy(input, a, 32);
        tls12_copy(input + 32, label_seed, label_seed_length);
        fadal_hmac_sha256(secret, secret_length, input,
                          32 + label_seed_length, block);
        take = output_length - produced;
        if (take > 32) {
            take = 32;
        }
        tls12_copy(output + produced, block, take);
        produced += take;
        if (produced == output_length) {
            break;
        }
        fadal_hmac_sha256(secret, secret_length, a, 32, next_a);
        tls12_copy(a, next_a, 32);
    }
    return 0;
}

fadal_net_u32 fadal_tls12_finished_sha256(
    const fadal_net_u8 master_secret[48], const char *label,
    const fadal_net_u8 transcript_hash[32], fadal_net_u8 verify_data[12])
{
    fadal_net_u32 length = 0;
    const char *cursor = label;

    if (master_secret == 0 || label == 0 || transcript_hash == 0 ||
        verify_data == 0) {
        return 1;
    }
    while (cursor[length] != '\0') {
        ++length;
        if (length > 64) {
            return 1;
        }
    }
    return fadal_tls12_prf_sha256(master_secret, 48,
                                  (const fadal_net_u8 *)label, length,
                                  transcript_hash, 32, verify_data, 12);
}
