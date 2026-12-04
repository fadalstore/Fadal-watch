#include "fadalpkg.h"
#include "vfs.h"

typedef unsigned short u16;

#define FADALPKG_DB_FILE "FADALPKG.DB"
#define FADALPKG_MAGIC 0x474b5046u
#define FADALPKG_VERSION 1u
#define FADALPKG_KIND_NATIVE 1u
#define FADALPKG_STATE_INSTALLED 1u
#define FADALPKG_TRUST_ANCHOR 0x5f4f5346u

struct fadalpkg_record {
    char name[FADALPKG_MAX_NAME];
    char version[FADALPKG_MAX_VERSION];
    fadalpkg_u8 kind;
    fadalpkg_u8 state;
    fadalpkg_u32 manifest_hash;
    fadalpkg_u32 signature_tag;
};

struct fadalpkg_db {
    fadalpkg_u32 magic;
    u16 version;
    fadalpkg_u8 count;
    fadalpkg_u8 reserved;
    fadalpkg_u32 generation;
    struct fadalpkg_record records[FADALPKG_MAX_RECORDS];
    fadalpkg_u32 checksum;
};

static struct fadalpkg_db package_db;
static fadalpkg_u8 package_db_ready;

static void pkg_zero(void *memory, fadalpkg_u32 size) {
    fadalpkg_u8 *bytes = (fadalpkg_u8 *)memory;
    while (size--) *bytes++ = 0;
}

static void pkg_copy(void *destination, const void *source, fadalpkg_u32 size) {
    fadalpkg_u8 *out = (fadalpkg_u8 *)destination;
    const fadalpkg_u8 *in = (const fadalpkg_u8 *)source;
    while (size--) *out++ = *in++;
}

static fadalpkg_u32 pkg_hash(const fadalpkg_u8 *data, fadalpkg_u32 length) {
    fadalpkg_u32 hash = 2166136261u;
    while (length--) {
        hash ^= *data++;
        hash *= 16777619u;
    }
    return hash;
}

static fadalpkg_u8 pkg_equal(const char *left, const char *right, fadalpkg_u32 length) {
    fadalpkg_u32 index;
    for (index = 0; index < length; index++) if (left[index] != right[index]) return 0;
    return right[length] == '\0';
}

static fadalpkg_u8 pkg_manifest_key(const fadalpkg_u8 *key, fadalpkg_u32 length,
                                    fadalpkg_u32 *order) {
    static const char *keys[] = {"name", "version", "format", "entry",
                                 "requires", "payload", "policy"};
    fadalpkg_u32 index;
    for (index = 0; index < sizeof(keys) / sizeof(keys[0]); index++) {
        if (pkg_equal((const char *)key, keys[index], length)) {
            *order = index;
            return 1;
        }
    }
    return 0;
}

static fadalpkg_u8 pkg_manifest_canonical(const fadalpkg_u8 *manifest,
                                          fadalpkg_u32 length) {
    fadalpkg_u32 offset = 0;
    fadalpkg_u32 last_order = 0;
    fadalpkg_u32 seen = 0;
    fadalpkg_u8 first = 1;
    while (offset < length) {
        fadalpkg_u32 key_start = offset;
        fadalpkg_u32 key_length;
        fadalpkg_u32 order;
        fadalpkg_u32 value_length = 0;
        if (manifest[offset] < 'a' || manifest[offset] > 'z') return 0;
        while (offset < length && manifest[offset] != '=') {
            if (manifest[offset] < 'a' || manifest[offset] > 'z') return 0;
            offset++;
        }
        if (offset >= length || offset == key_start) return 0;
        key_length = offset - key_start;
        if (!pkg_manifest_key(manifest + key_start, key_length, &order)) return 0;
        if (!first && order <= last_order) return 0;
        if (seen & (1u << order)) return 0;
        seen |= 1u << order;
        last_order = order;
        first = 0;
        offset++;
        while (offset < length && manifest[offset] != '\n') {
            if (manifest[offset] < 33 || manifest[offset] > 126) return 0;
            value_length++;
            if (value_length > 127) return 0;
            offset++;
        }
        if (value_length == 0 || offset >= length) return 0;
        offset++;
    }
    return (seen & 7u) == 7u;
}

static fadalpkg_u32 pkg_db_checksum(const struct fadalpkg_db *db) {
    return pkg_hash((const fadalpkg_u8 *)db,
                    (fadalpkg_u32)((const fadalpkg_u8 *)&db->checksum - (const fadalpkg_u8 *)db));
}

static fadalpkg_u8 pkg_valid(const struct fadalpkg_db *db, fadalpkg_u32 size) {
    if (size != sizeof(*db) || db->magic != FADALPKG_MAGIC ||
        db->version != FADALPKG_VERSION || db->count > FADALPKG_MAX_RECORDS) return 0;
    return db->checksum == pkg_db_checksum(db);
}

static fadalpkg_u8 pkg_save(void) {
    package_db.checksum = pkg_db_checksum(&package_db);
    return vfs_write_file(FADALPKG_DB_FILE, (const vfs_u8 *)&package_db,
                          sizeof(package_db)) != 0;
}

fadalpkg_u8 fadalpkg_init(void) {
    struct fadalpkg_db loaded;
    vfs_u32 size = 0;
    if (!vfs_is_mounted()) return FADALPKG_FAIL;
    if (vfs_read_file(FADALPKG_DB_FILE, (vfs_u8 *)&loaded, sizeof(loaded), &size) &&
        pkg_valid(&loaded, size)) {
        pkg_copy(&package_db, &loaded, sizeof(package_db));
        package_db_ready = 1;
        return FADALPKG_OK;
    }
    pkg_zero(&package_db, sizeof(package_db));
    package_db.magic = FADALPKG_MAGIC;
    package_db.version = FADALPKG_VERSION;
    package_db.generation = 1;
    package_db_ready = pkg_save();
    return package_db_ready;
}

fadalpkg_u8 fadalpkg_verify_manifest(const fadalpkg_u8 *manifest,
                                     fadalpkg_u32 length,
                                     const char *key_id,
                                     fadalpkg_u32 signature_tag) {
    /* Bootstrap trust envelope: bounded canonical bytes + pinned key id + tag.
       This is deliberately not presented as public-key cryptography. */
    if (!manifest || !length || length > 2048 || !key_id ||
        !pkg_equal(key_id, "fadal-root-1", 12) ||
        !pkg_manifest_canonical(manifest, length)) return 0;
    return (pkg_hash(manifest, length) ^ FADALPKG_TRUST_ANCHOR) == signature_tag;
}

fadalpkg_u8 fadalpkg_manifest_self_test(void) {
    static const fadalpkg_u8 valid[] =
        "name=test\nversion=1.0\nformat=fadal-native-v1\n";
    static const fadalpkg_u8 unknown[] =
        "name=test\nversion=1.0\nformat=fadal-native-v1\nunknown=x\n";
    static const fadalpkg_u8 duplicate[] =
        "name=test\nname=again\nversion=1.0\nformat=fadal-native-v1\n";
    static const fadalpkg_u8 reordered[] =
        "version=1.0\nname=test\nformat=fadal-native-v1\n";
    static const fadalpkg_u8 spaced[] =
        "name=test value\nversion=1.0\nformat=fadal-native-v1\n";
    fadalpkg_u32 tag = pkg_hash(valid, sizeof(valid) - 1) ^ FADALPKG_TRUST_ANCHOR;
    return fadalpkg_verify_manifest(valid, sizeof(valid) - 1, "fadal-root-1", tag) &&
        !fadalpkg_verify_manifest(valid, sizeof(valid) - 1, "unknown-key", tag) &&
        !fadalpkg_verify_manifest(valid, sizeof(valid) - 1, "fadal-root-1", tag ^ 1u) &&
        !fadalpkg_verify_manifest(unknown, sizeof(unknown) - 1, "fadal-root-1",
                                  pkg_hash(unknown, sizeof(unknown) - 1) ^ FADALPKG_TRUST_ANCHOR) &&
        !fadalpkg_verify_manifest(duplicate, sizeof(duplicate) - 1, "fadal-root-1",
                                  pkg_hash(duplicate, sizeof(duplicate) - 1) ^ FADALPKG_TRUST_ANCHOR) &&
        !fadalpkg_verify_manifest(reordered, sizeof(reordered) - 1, "fadal-root-1",
                                  pkg_hash(reordered, sizeof(reordered) - 1) ^ FADALPKG_TRUST_ANCHOR) &&
        !fadalpkg_verify_manifest(spaced, sizeof(spaced) - 1, "fadal-root-1",
                                  pkg_hash(spaced, sizeof(spaced) - 1) ^ FADALPKG_TRUST_ANCHOR);
}

fadalpkg_u8 fadalpkg_is_installed(const char *name, fadalpkg_u32 length) {
    fadalpkg_u32 index;
    if (!package_db_ready || !name || !length || length >= FADALPKG_MAX_NAME) return 0;
    for (index = 0; index < package_db.count; index++) {
        if (package_db.records[index].state == FADALPKG_STATE_INSTALLED &&
            pkg_equal(package_db.records[index].name, name, length)) return 1;
    }
    return 0;
}

fadalpkg_u8 fadalpkg_install_fnet_utils(void) {
    static const fadalpkg_u8 manifest[] =
        "name=fnet-utils\nversion=0.1.0\nformat=fadal-native-v1\n";
    static const char name[] = "fnet-utils";
    struct fadalpkg_record *record;
    fadalpkg_u32 index;
    if (!package_db_ready || !fadalpkg_verify_manifest(manifest, sizeof(manifest) - 1,
                                                        "fadal-root-1",
                                                        pkg_hash(manifest, sizeof(manifest) - 1) ^ FADALPKG_TRUST_ANCHOR)) return 0;
    if (fadalpkg_is_installed(name, sizeof(name) - 1)) return 1;
    if (package_db.count >= FADALPKG_MAX_RECORDS) return 0;
    record = &package_db.records[package_db.count++];
    pkg_zero(record, sizeof(*record));
    for (index = 0; index < sizeof(name) - 1; index++) record->name[index] = name[index];
    record->version[0] = '0'; record->version[1] = '.'; record->version[2] = '1';
    record->version[3] = '.'; record->version[4] = '0';
    record->kind = FADALPKG_KIND_NATIVE;
    record->state = FADALPKG_STATE_INSTALLED;
    record->manifest_hash = pkg_hash(manifest, sizeof(manifest) - 1);
    record->signature_tag = record->manifest_hash ^ FADALPKG_TRUST_ANCHOR;
    package_db.generation++;
    return pkg_save();
}

fadalpkg_u8 fadalpkg_install_fnet_scan(void) {
    static const fadalpkg_u8 manifest[] =
        "name=fnet-scan\nversion=0.1.0\nformat=fadal-native-v1\n"
        "entry=fnet-scan\nrequires=fnet-utils\n";
    static const char name[] = "fnet-scan";
    struct fadalpkg_record *record;
    fadalpkg_u32 index;
    if (!package_db_ready || !fadalpkg_is_installed("fnet-utils", 10) ||
        !fadalpkg_verify_manifest(manifest, sizeof(manifest) - 1,
                                  "fadal-root-1",
                                  pkg_hash(manifest, sizeof(manifest) - 1) ^ FADALPKG_TRUST_ANCHOR)) return 0;
    if (fadalpkg_is_installed(name, sizeof(name) - 1)) return 1;
    if (package_db.count >= FADALPKG_MAX_RECORDS) return 0;
    record = &package_db.records[package_db.count++];
    pkg_zero(record, sizeof(*record));
    for (index = 0; index < sizeof(name) - 1; index++) record->name[index] = name[index];
    record->version[0] = '0'; record->version[1] = '.'; record->version[2] = '1';
    record->version[3] = '.'; record->version[4] = '0';
    record->kind = FADALPKG_KIND_NATIVE;
    record->state = FADALPKG_STATE_INSTALLED;
    record->manifest_hash = pkg_hash(manifest, sizeof(manifest) - 1);
    record->signature_tag = record->manifest_hash ^ FADALPKG_TRUST_ANCHOR;
    package_db.generation++;
    return pkg_save();
}

fadalpkg_u32 fadalpkg_list(char *output, fadalpkg_u32 capacity) {
    fadalpkg_u32 index, written = 0;
    if (!output || capacity < 2 || !package_db_ready) return 0;
    for (index = 0; index < package_db.count; index++) {
        struct fadalpkg_record *record = &package_db.records[index];
        fadalpkg_u32 byte = 0;
        if (record->state != FADALPKG_STATE_INSTALLED) continue;
        while (byte < sizeof(record->name) && record->name[byte] && written + 1 < capacity)
            output[written++] = record->name[byte++];
        if (written + 1 < capacity) output[written++] = '\n';
    }
    output[written] = '\0';
    return written;
}
