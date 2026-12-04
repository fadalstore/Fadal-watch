#ifndef FADAL_PACKAGE_H
#define FADAL_PACKAGE_H

typedef unsigned char fadalpkg_u8;
typedef unsigned int fadalpkg_u32;

#define FADALPKG_OK 1
#define FADALPKG_FAIL 0
#define FADALPKG_MAX_NAME 16
#define FADALPKG_MAX_VERSION 12
#define FADALPKG_MAX_RECORDS 8

fadalpkg_u8 fadalpkg_init(void);
fadalpkg_u8 fadalpkg_install_fnet_utils(void);
fadalpkg_u8 fadalpkg_install_fnet_scan(void);
fadalpkg_u8 fadalpkg_is_installed(const char *name, fadalpkg_u32 length);
fadalpkg_u8 fadalpkg_verify_manifest(const fadalpkg_u8 *manifest,
                                     fadalpkg_u32 length,
                                     const char *key_id,
                                     fadalpkg_u32 signature_tag);
fadalpkg_u8 fadalpkg_manifest_self_test(void);
fadalpkg_u32 fadalpkg_list(char *output, fadalpkg_u32 capacity);

#endif
