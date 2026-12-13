#include "rsa2048.h"

#define RSA_LIMBS 64U

static fadal_net_u32 cmp(const fadal_net_u32 *a, const fadal_net_u32 *b) {
    fadal_net_u32 i;
    for (i = RSA_LIMBS; i != 0U; i--) {
        if (a[i - 1U] > b[i - 1U]) return 1U;
        if (a[i - 1U] < b[i - 1U]) return 0U;
    }
    return 2U;
}
static fadal_net_u32 sub(const fadal_net_u32 *a, const fadal_net_u32 *b, fadal_net_u32 *out) {
    fadal_net_u32 borrow = 0U, i;
    for (i = 0U; i < RSA_LIMBS; i++) {
        fadal_net_u32 bi = b[i] + borrow;
        fadal_net_u32 overflow = (bi < b[i]) ? 1U : 0U;
        fadal_net_u32 value = a[i] - bi;
        if (value > a[i]) overflow = 1U;
        out[i] = value;
        borrow = overflow;
    }
    return borrow;
}
static void add_mod(const fadal_net_u32 *a, const fadal_net_u32 *b, const fadal_net_u32 *n, fadal_net_u32 *out) {
    fadal_net_u32 carry = 0U, i;
    for (i = 0U; i < RSA_LIMBS; i++) {
        fadal_net_u32 sum = a[i] + b[i];
        fadal_net_u32 carry1 = (sum < a[i]) ? 1U : 0U;
        fadal_net_u32 sum2 = sum + carry;
        fadal_net_u32 carry2 = (sum2 < sum) ? 1U : 0U;
        out[i] = sum2;
        carry = (carry1 != 0U || carry2 != 0U) ? 1U : 0U;
    }
    if (carry != 0U || cmp(out, n) == 1U || cmp(out, n) == 2U) {
        fadal_net_u32 reduced[RSA_LIMBS];
        (void)sub(out, n, reduced);
        for (i = 0U; i < RSA_LIMBS; i++) out[i] = reduced[i];
    }
}
static void mul_mod(const fadal_net_u32 *left, const fadal_net_u32 *right, const fadal_net_u32 *n, fadal_net_u32 *out) {
    fadal_net_u32 accumulator[RSA_LIMBS] = {0}, current[RSA_LIMBS], next[RSA_LIMBS], i, bit;
    for (i = 0U; i < RSA_LIMBS; i++) current[i] = left[i];
    for (i = 0U; i < RSA_LIMBS; i++) { for (bit = 0U; bit < 32U; bit++) { if (((right[i] >> bit) & 1U) != 0U) { add_mod(accumulator, current, n, next); for (fadal_net_u32 j = 0U; j < RSA_LIMBS; j++) accumulator[j] = next[j]; } add_mod(current, current, n, next); for (fadal_net_u32 j = 0U; j < RSA_LIMBS; j++) current[j] = next[j]; } }
    for (i = 0U; i < RSA_LIMBS; i++) out[i] = accumulator[i];
}
static void decode(const fadal_net_u8 *bytes, fadal_net_u32 *limbs) { fadal_net_u32 i; for (i = 0U; i < RSA_LIMBS; i++) { fadal_net_u32 p = 252U - i * 4U; limbs[i] = ((fadal_net_u32)bytes[p] << 24) | ((fadal_net_u32)bytes[p + 1U] << 16) | ((fadal_net_u32)bytes[p + 2U] << 8) | bytes[p + 3U]; } }
static void encode(const fadal_net_u32 *limbs, fadal_net_u8 *bytes) { fadal_net_u32 i; for (i = 0U; i < RSA_LIMBS; i++) { fadal_net_u32 p = 252U - i * 4U; bytes[p] = (fadal_net_u8)(limbs[i] >> 24); bytes[p + 1U] = (fadal_net_u8)(limbs[i] >> 16); bytes[p + 2U] = (fadal_net_u8)(limbs[i] >> 8); bytes[p + 3U] = (fadal_net_u8)limbs[i]; } }

fadal_net_u32 fadal_rsa2048_public_key_init(fadal_rsa2048_public_key *key, const fadal_net_u8 modulus[256], fadal_net_u32 exponent) {
    fadal_net_u32 nonzero = 0U, i; if (key == 0 || modulus == 0 || exponent != 65537U || (modulus[0] & 0x80U) == 0U || (modulus[255] & 1U) == 0U) return 1U; decode(modulus, key->modulus); for (i = 0U; i < RSA_LIMBS; i++) nonzero |= key->modulus[i]; if (nonzero == 0U) return 2U; key->valid = 1U; return 0U;
}

fadal_net_u32 fadal_rsa2048_verify_sha256(const fadal_rsa2048_public_key *key, const fadal_net_u8 signature[256], const fadal_net_u8 digest[32]) {
    static const fadal_net_u8 digest_info[19] = {0x30,0x31,0x30,0x0d,0x06,0x09,0x60,0x86,0x48,0x01,0x65,0x03,0x04,0x02,0x01,0x05,0x00,0x04,0x20};
    fadal_net_u32 s[RSA_LIMBS], result[RSA_LIMBS], temp[RSA_LIMBS], i, mismatch = 0U; fadal_net_u8 encoded[256];
    if (key == 0 || signature == 0 || digest == 0 || key->valid == 0U) return 1U;
    decode(signature, s);
    if (cmp(s, key->modulus) != 0U) return 2U;
    for (i = 0U; i < RSA_LIMBS; i++) result[i] = s[i];
    for (i = 0U; i < 16U; i++) {
        mul_mod(result, result, key->modulus, temp);
        for (fadal_net_u32 j = 0U; j < RSA_LIMBS; j++) result[j] = temp[j];
    }
    mul_mod(result, s, key->modulus, temp);
    encode(temp, encoded);
    mismatch |= (encoded[0] != 0x00U) | (encoded[1] != 0x01U); for (i = 2U; i < 204U; i++) mismatch |= (encoded[i] != 0xffU); mismatch |= (encoded[204U] != 0x00U); for (i = 0U; i < 19U; i++) mismatch |= (encoded[205U + i] != digest_info[i]); for (i = 0U; i < 32U; i++) mismatch |= (encoded[224U + i] != digest[i]); return mismatch == 0U ? 0U : 3U;
}
