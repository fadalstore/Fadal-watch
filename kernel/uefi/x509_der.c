#include "x509_der.h"

#define DER_SEQUENCE 0x30U
#define DER_BIT_STRING 0x03U

void fadal_der_init(fadal_der_reader *reader, const fadal_net_u8 *data, fadal_net_u32 length) {
    reader->data = data; reader->length = length; reader->offset = 0;
}

fadal_net_u32 fadal_der_next(fadal_der_reader *reader, fadal_der_tlv *tlv) {
    fadal_net_u8 first; fadal_net_u32 count, value_length, i;
    if (reader == 0 || tlv == 0 || reader->data == 0 || reader->offset >= reader->length) return 1U;
    first = reader->data[reader->offset++];
    if ((first & 0x1fU) == 0x1fU || first == 0U) return 2U;
    if (reader->offset >= reader->length) return 3U;
    first = reader->data[reader->offset++];
    if ((first & 0x80U) == 0U) { count = 0U; value_length = first; }
    else {
        count = first & 0x7fU;
        if (count == 0U || count > 4U || reader->offset + count > reader->length) return 4U;
        if (reader->data[reader->offset] == 0U) return 5U;
        value_length = 0U;
        for (i = 0U; i < count; i++) value_length = (value_length << 8) | reader->data[reader->offset++];
        if (value_length < 128U) return 6U;
    }
    if (value_length > reader->length - reader->offset) return 7U;
    tlv->tag = (fadal_net_u8)(reader->data[reader->offset - (count ? count + 2U : 2U)]);
    tlv->value = reader->data + reader->offset;
    tlv->length = value_length;
    reader->offset += value_length;
    return 0U;
}

fadal_net_u32 fadal_x509_certificate_shape(const fadal_net_u8 *der, fadal_net_u32 length) {
    fadal_der_reader outer, tbs, algorithm; fadal_der_tlv certificate, fields[3]; fadal_net_u32 i;
    if (der == 0 || length < 8U) return 1U;
    fadal_der_init(&outer, der, length);
    if (fadal_der_next(&outer, &certificate) != 0U || certificate.tag != DER_SEQUENCE || outer.offset != length) return 2U;
    fadal_der_init(&tbs, certificate.value, certificate.length);
    for (i = 0U; i < 3U; i++) if (fadal_der_next(&tbs, &fields[i]) != 0U) return 3U;
    if (fields[0].tag != DER_SEQUENCE || fields[1].tag != DER_SEQUENCE || fields[2].tag != DER_BIT_STRING || fields[2].length < 1U || fields[2].value[0] > 7U || tbs.offset != certificate.length) return 4U;
    fadal_der_init(&algorithm, fields[1].value, fields[1].length);
    if (fadal_der_next(&algorithm, &fields[0]) != 0U || fields[0].tag == 0U || algorithm.offset > fields[1].length) return 5U;
    return 0U;
}
