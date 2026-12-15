#include <stdio.h>
#include <string.h>
#include "tls12.h"

static int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return c - 'A' + 10;
}

static int from_hex(const char *text, fadal_net_u8 *out, unsigned length)
{
    unsigned i;
    for (i = 0; i < length; ++i) {
        out[i] = (fadal_net_u8)((hex_value(text[i * 2]) << 4) |
                                 hex_value(text[i * 2 + 1]));
    }
    return 0;
}

int main(void)
{
    fadal_net_u8 secret[16];
    fadal_net_u8 output[64];
    fadal_net_u8 expected[64];
    static const char expected_hex[] =
        "72c350bc08df2a9dfede75c55a1612281929c452d032b6905f95304b92684d1b"
        "a55aa8e50a59b129a9f8e278390bad59b89a9c31c9b14aab354d9c2427421d24";

    memset(secret, 0x0b, sizeof(secret));
    from_hex(expected_hex, expected, sizeof(expected));
    if (fadal_tls12_prf_sha256(secret, sizeof(secret),
                               (const fadal_net_u8 *)"test label", 10,
                               (const fadal_net_u8 *)"seed", 4,
                               output, sizeof(output)) != 0 ||
        memcmp(output, expected, sizeof(output)) != 0) {
        fprintf(stderr, "FAIL: TLS 1.2 SHA-256 PRF vector\n");
        return 1;
    }
    printf("PASS: TLS 1.2 SHA-256 PRF vector\n");
    return 0;
}
