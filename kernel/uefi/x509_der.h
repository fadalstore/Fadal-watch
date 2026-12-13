#ifndef FADAL_UEFI_X509_DER_H
#define FADAL_UEFI_X509_DER_H

#include "net.h"

typedef struct {
    const fadal_net_u8 *data;
    fadal_net_u32 length;
    fadal_net_u32 offset;
} fadal_der_reader;

typedef struct {
    fadal_net_u8 tag;
    const fadal_net_u8 *value;
    fadal_net_u32 length;
} fadal_der_tlv;

void fadal_der_init(fadal_der_reader *reader, const fadal_net_u8 *data, fadal_net_u32 length);
fadal_net_u32 fadal_der_next(fadal_der_reader *reader, fadal_der_tlv *tlv);
fadal_net_u32 fadal_x509_certificate_shape(const fadal_net_u8 *der, fadal_net_u32 length);

#endif
