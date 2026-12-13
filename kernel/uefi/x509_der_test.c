#include <stdio.h>
#include "x509_der.h"

int main(void) {
    static const unsigned char valid[] = {0x30,0x0c,0x30,0x02,0x02,0x00,0x30,0x02,0x06,0x00,0x03,0x02,0x00,0x00};
    static const unsigned char truncated[] = {0x30,0x82,0x01};
    static const unsigned char indefinite[] = {0x30,0x80,0x00,0x00};
    if (fadal_x509_certificate_shape(valid, sizeof(valid)) != 0U) return 1;
    if (fadal_x509_certificate_shape(truncated, sizeof(truncated)) == 0U) return 2;
    if (fadal_x509_certificate_shape(indefinite, sizeof(indefinite)) == 0U) return 3;
    puts("X.509 DER bounds vectors passed"); return 0;
}
