#include <stdio.h>
#include <string.h>
#include "tls_foundation.h"

static int hex(const char *s, unsigned char *out) {
    int n = 0; unsigned int value;
    while (s[0] && s[1]) { if (sscanf(s, "%2x", &value) != 1) return -1; out[n++] = (unsigned char)value; s += 2; }
    return n;
}

int main(void) {
    unsigned char digest[32], expected[32], prk[32], out[42], wanted[42];
    unsigned char salt[13], ikm[22], info[10]; fadal_sha256_context context; int i;
    fadal_sha256_init(&context); fadal_sha256_update(&context, (const unsigned char *)"abc", 3); fadal_sha256_final(&context, digest);
    hex("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", expected);
    if (memcmp(digest, expected, 32) != 0) return 1;
    for (i = 0; i < 13; i++) salt[i] = (unsigned char)i;
    for (i = 0; i < 22; i++) ikm[i] = 0x0b;
    for (i = 0; i < 10; i++) info[i] = (unsigned char)(0xf0 + i);
    if (fadal_hkdf_sha256_extract(salt, 13, ikm, 22, prk) != 0) return 2;
    hex("077709362c2e32df0ddc3f0dc47bba6390b6c73bb50f9c3122ec844ad7c2b3e5", expected);
    if (memcmp(prk, expected, 32) != 0) return 3;
    if (fadal_hkdf_sha256_expand(prk, info, 10, out, 42) != 0) return 4;
    hex("3cb25f25faacd57a90434f64d0362f2a2d2d0a90cf1a5a4c5db02d56ecc4c5bf34007208d5b887185865", wanted);
    if (memcmp(out, wanted, 42) != 0) return 5;
    puts("TLS foundation vectors passed: SHA-256 and HKDF-SHA256"); return 0;
}
