#include "fat12.h"
#include "slab.h"

#define FAT12_SECTOR_SIZE 512
#define FAT12_TOTAL_SECTORS 64
#define FAT12_RESERVED_SECTORS 1
#define FAT12_FAT_COUNT 2
#define FAT12_SECTORS_PER_FAT 1
#define FAT12_ROOT_ENTRIES 16
#define FAT12_ROOT_SECTORS ((FAT12_ROOT_ENTRIES * 32 + FAT12_SECTOR_SIZE - 1) / FAT12_SECTOR_SIZE)
#define FAT12_DATA_START (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT + FAT12_ROOT_SECTORS)
#define FAT12_MAX_CLUSTER (FAT12_TOTAL_SECTORS - FAT12_DATA_START + 1)
#define FAT12_EOC 0x0fff
#define FAT12_FREE 0x0000
#define FAT12_ATTR_ARCHIVE 0x20
#define FAT12_ATTR_DIRECTORY 0x10

typedef unsigned short fat12_u16;

struct fat12_dirent {
    fat12_u8 name[11];
    fat12_u8 attributes;
    fat12_u8 reserved;
    fat12_u8 create_time_tenths;
    fat12_u16 create_time;
    fat12_u16 create_date;
    fat12_u16 access_date;
    fat12_u16 first_cluster_high;
    fat12_u16 write_time;
    fat12_u16 write_date;
    fat12_u16 first_cluster;
    fat12_u32 size;
} __attribute__((packed));

static fat12_u8 volume[FAT12_TOTAL_SECTORS * FAT12_SECTOR_SIZE];
static fat12_u32 last_allocated_clusters;
static fat12_u8 mounted;
static fat12_u32 root_entries;

static void zero_bytes(fat12_u8 *target, fat12_u32 count) {
    for (fat12_u32 index = 0; index < count; index++) {
        target[index] = 0;
    }
}

static void copy_bytes(fat12_u8 *target, const fat12_u8 *source, fat12_u32 count) {
    for (fat12_u32 index = 0; index < count; index++) {
        target[index] = source[index];
    }
}

static fat12_u8 upper_ascii(fat12_u8 value) {
    if (value >= 'a' && value <= 'z') {
        return (fat12_u8)(value - 'a' + 'A');
    }
    return value;
}

static fat12_u8 *fat_table(fat12_u32 copy) {
    return &volume[(FAT12_RESERVED_SECTORS + copy * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE];
}

static fat12_u16 fat_get(const fat12_u8 *fat, fat12_u16 cluster) {
    fat12_u32 offset = cluster + cluster / 2;
    fat12_u16 value = (fat12_u16)fat[offset] | ((fat12_u16)fat[offset + 1] << 8);
    if (cluster & 1) {
        return (fat12_u16)(value >> 4) & 0x0fff;
    }
    return value & 0x0fff;
}

static void fat_set(fat12_u8 *fat, fat12_u16 cluster, fat12_u16 value) {
    fat12_u32 offset = cluster + cluster / 2;
    fat12_u16 current = (fat12_u16)fat[offset] | ((fat12_u16)fat[offset + 1] << 8);
    value &= 0x0fff;
    if (cluster & 1) {
        current = (fat12_u16)((current & 0x000f) | (value << 4));
    } else {
        current = (fat12_u16)((current & 0xf000) | value);
    }
    fat[offset] = (fat12_u8)(current & 0xff);
    fat[offset + 1] = (fat12_u8)(current >> 8);
}

static fat12_u32 cluster_offset(fat12_u16 cluster) {
    return (FAT12_DATA_START + cluster - 2) * FAT12_SECTOR_SIZE;
}

static fat12_u16 find_free_cluster(const fat12_u8 *fat) {
    for (fat12_u16 cluster = 2; cluster <= FAT12_MAX_CLUSTER; cluster++) {
        if (fat_get(fat, cluster) == FAT12_FREE) {
            return cluster;
        }
    }
    return 0;
}

static fat12_u8 make_short_name(const char *source, fat12_u8 target[11]) {
    fat12_u32 index = 0;
    fat12_u32 target_index = 0;
    for (fat12_u32 slot = 0; slot < 11; slot++) {
        target[slot] = ' ';
    }
    while (source[index] != '\0' && source[index] != '.' && target_index < 8) {
        target[target_index++] = upper_ascii((fat12_u8)source[index++]);
    }
    if (source[index] == '.') {
        index++;
    }
    target_index = 8;
    while (source[index] != '\0' && target_index < 11) {
        target[target_index++] = upper_ascii((fat12_u8)source[index++]);
    }
    return source[index] == '\0';
}

void fat12_format(void) {
    zero_bytes(volume, sizeof(volume));
    volume[0] = 0xeb;
    volume[1] = 0x3c;
    volume[2] = 0x90;
    copy_bytes(&volume[3], (const fat12_u8 *)"FADAL12 ", 8);
    volume[11] = 0x00;
    volume[12] = 0x02;
    volume[13] = 0x01;
    volume[14] = FAT12_RESERVED_SECTORS;
    volume[16] = FAT12_FAT_COUNT;
    volume[17] = FAT12_ROOT_ENTRIES;
    volume[19] = FAT12_TOTAL_SECTORS;
    volume[21] = 0xf0;
    volume[22] = FAT12_SECTORS_PER_FAT;
    volume[24] = 1;
    volume[26] = 1;
    volume[38] = 0x29;
    volume[43] = 'F';
    volume[44] = 'A';
    volume[45] = 'D';
    volume[46] = 'A';
    volume[47] = 'L';
    volume[48] = ' '; 
    volume[49] = 'F';
    volume[50] = 'A';
    volume[51] = 'T';
    volume[52] = '1';
    volume[53] = '2';
    volume[54] = ' '; 
    volume[55] = ' '; 
    volume[56] = ' '; 
    volume[510] = 0x55;
    volume[511] = 0xaa;
    for (fat12_u32 copy = 0; copy < FAT12_FAT_COUNT; copy++) {
        fat12_u8 *fat = fat_table(copy);
        fat[0] = 0xf0;
        fat[1] = 0xff;
        fat[2] = 0xff;
    }
    last_allocated_clusters = 0;
    mounted = 1;
    root_entries = 0;
}

fat12_u8 fat12_mount(void) {
    if (volume[510] != 0x55 || volume[511] != 0xaa ||
        volume[11] != 0x00 || volume[12] != 0x02 || volume[13] != 1 ||
        volume[14] != FAT12_RESERVED_SECTORS || volume[16] != FAT12_FAT_COUNT ||
        volume[17] != FAT12_ROOT_ENTRIES || volume[19] != FAT12_TOTAL_SECTORS ||
        volume[22] != FAT12_SECTORS_PER_FAT || volume[21] != 0xf0) {
        mounted = 0;
        root_entries = 0;
        return 0;
    }
    const fat12_u8 *fat = fat_table(0);
    if (fat[0] != 0xf0 || fat[1] != 0xff || fat[2] != 0xff) {
        mounted = 0;
        root_entries = 0;
        return 0;
    }
    root_entries = 0;
    fat12_u32 root_offset = (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
    for (fat12_u32 index = 0; index < FAT12_ROOT_ENTRIES; index++) {
        struct fat12_dirent *entry = (struct fat12_dirent *)(volume + root_offset + index * sizeof(struct fat12_dirent));
        if (entry->name[0] != 0x00 && entry->name[0] != 0xe5 && entry->attributes != 0x0f) {
            root_entries++;
        }
    }
    mounted = 1;
    return 1;
}

fat12_u8 fat12_is_mounted(void) {
    return mounted;
}

fat12_u32 fat12_root_entry_count(void) {
    return root_entries;
}

fat12_u32 fat12_list_root(char *output, fat12_u32 capacity) {
    if (!mounted || output == (char *)0 || capacity == 0) {
        return 0;
    }
    fat12_u32 written = 0;
    fat12_u32 root_offset = (FAT12_RESERVED_SECTORS +
        FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
    for (fat12_u32 index = 0; index < FAT12_ROOT_ENTRIES; index++) {
        struct fat12_dirent *entry = (struct fat12_dirent *)
            (volume + root_offset + index * sizeof(struct fat12_dirent));
        if (entry->name[0] == 0x00 || entry->name[0] == 0xe5 ||
            entry->attributes == 0x0f) {
            continue;
        }
        fat12_u32 base_end = 8;
        while (base_end > 0 && entry->name[base_end - 1] == ' ') {
            base_end--;
        }
        fat12_u32 ext_end = 11;
        while (ext_end > 8 && entry->name[ext_end - 1] == ' ') {
            ext_end--;
        }
        fat12_u32 needed = base_end + (ext_end > 8 ? 1 + ext_end - 8 : 0) + 1;
        if (written + needed > capacity) {
            break;
        }
        for (fat12_u32 part = 0; part < base_end; part++) {
            output[written++] = (char)entry->name[part];
        }
        if (ext_end > 8) {
            output[written++] = '.';
            for (fat12_u32 part = 8; part < ext_end; part++) {
                output[written++] = (char)entry->name[part];
            }
        }
        output[written++] = '\n';
    }
    return written;
}

static struct fat12_dirent *fat12_find_root_entry(const fat12_u8 short_name[11]) {
    fat12_u32 root_offset = (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
    for (fat12_u32 index = 0; index < FAT12_ROOT_ENTRIES; index++) {
        struct fat12_dirent *entry = (struct fat12_dirent *)(volume + root_offset + index * sizeof(struct fat12_dirent));
        fat12_u8 matches = entry->name[0] != 0x00 && entry->name[0] != 0xe5 && entry->attributes != 0x0f;
        for (fat12_u32 byte = 0; matches && byte < sizeof(entry->name); byte++) {
            if (entry->name[byte] != short_name[byte]) matches = 0;
        }
        if (matches) return entry;
    }
    return (struct fat12_dirent *)0;
}

static struct fat12_dirent *fat12_find_cluster_entry(fat12_u16 cluster,
                                                      const fat12_u8 short_name[11]) {
    struct fat12_dirent *entries = (struct fat12_dirent *)(volume + cluster_offset(cluster));
    for (fat12_u32 index = 0; index < FAT12_SECTOR_SIZE / sizeof(struct fat12_dirent); index++) {
        struct fat12_dirent *entry = &entries[index];
        fat12_u8 matches = entry->name[0] != 0x00 && entry->name[0] != 0xe5 && entry->attributes != 0x0f;
        for (fat12_u32 byte = 0; matches && byte < sizeof(entry->name); byte++) {
            if (entry->name[byte] != short_name[byte]) matches = 0;
        }
        if (matches) return entry;
    }
    return (struct fat12_dirent *)0;
}

static fat12_u8 fat12_path_entry(const char *path, struct fat12_dirent *result) {
    fat12_u8 first_name[11];
    char directory[13];
    char leaf[13];
    fat12_u32 start = 0;
    fat12_u32 length = 0;
    fat12_u32 directory_length = 0;
    fat12_u32 leaf_length = 0;
    const char *separator;
    struct fat12_dirent *entry;
    if (!mounted || path == (const char *)0 || result == (struct fat12_dirent *)0) return 0;
    while (path[start] == '/') start++;
    while (path[length + start] != '\0' && path[length + start] != '/') length++;
    if (length == 0 || length > 12) return 0;
    separator = path + start + length;
    if (*separator == '\0') {
        for (fat12_u32 index = 0; index < length; index++) leaf[index] = path[start + index];
        leaf[length] = '\0';
        if (!make_short_name(leaf, first_name)) return 0;
        entry = fat12_find_root_entry(first_name);
    } else {
        directory_length = length;
        separator++;
        leaf_length = 0;
        while (separator[leaf_length] != '\0' && separator[leaf_length] != '/') leaf_length++;
        if (leaf_length == 0 || leaf_length > 12 || separator[leaf_length] != '\0') return 0;
        for (fat12_u32 index = 0; index < directory_length; index++) directory[index] = path[start + index];
        directory[directory_length] = '\0';
        for (fat12_u32 index = 0; index < leaf_length; index++) leaf[index] = separator[index];
        leaf[leaf_length] = '\0';
        fat12_u8 directory_name[11];
        if (!make_short_name(directory, directory_name)) return 0;
        entry = fat12_find_root_entry(directory_name);
        if (entry == (struct fat12_dirent *)0 ||
            (entry->attributes & FAT12_ATTR_DIRECTORY) == 0) return 0;
        fat12_u8 leaf_name[11];
        if (!make_short_name(leaf, leaf_name)) return 0;
        entry = fat12_find_cluster_entry(entry->first_cluster, leaf_name);
    }
    if (entry == (struct fat12_dirent *)0) return 0;
    copy_bytes((fat12_u8 *)result, (const fat12_u8 *)entry, sizeof(*result));
    return 1;
}

static fat12_u32 fat12_list_entries(struct fat12_dirent *entries, fat12_u32 count,
                                    char *output, fat12_u32 capacity) {
    fat12_u32 written = 0;
    for (fat12_u32 index = 0; index < count; index++) {
        struct fat12_dirent *entry = &entries[index];
        if (entry->name[0] == 0x00 || entry->name[0] == 0xe5 || entry->attributes == 0x0f ||
            entry->name[0] == '.') continue;
        fat12_u32 base_end = 8;
        while (base_end > 0 && entry->name[base_end - 1] == ' ') base_end--;
        fat12_u32 ext_end = 11;
        while (ext_end > 8 && entry->name[ext_end - 1] == ' ') ext_end--;
        fat12_u32 needed = base_end + (ext_end > 8 ? 1 + ext_end - 8 : 0) + 1;
        if (written + needed > capacity) break;
        for (fat12_u32 part = 0; part < base_end; part++) output[written++] = (char)entry->name[part];
        if (ext_end > 8) {
            output[written++] = '.';
            for (fat12_u32 part = 8; part < ext_end; part++) output[written++] = (char)entry->name[part];
        }
        output[written++] = '\n';
    }
    return written;
}

fat12_u32 fat12_list_path(const char *path, char *output, fat12_u32 capacity) {
    fat12_u8 name[11];
    struct fat12_dirent *directory;
    if (!mounted || output == (char *)0 || capacity == 0 || path == (const char *)0) return 0;
    if (path[0] == '\0' || (path[0] == '/' && path[1] == '\0')) {
        fat12_u32 root_offset = (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
        return fat12_list_entries((struct fat12_dirent *)(volume + root_offset), FAT12_ROOT_ENTRIES, output, capacity);
    }
    if (!make_short_name(path, name)) return 0;
    directory = fat12_find_root_entry(name);
    if (directory == (struct fat12_dirent *)0 ||
        (directory->attributes & FAT12_ATTR_DIRECTORY) == 0) return 0;
    return fat12_list_entries((struct fat12_dirent *)(volume + cluster_offset(directory->first_cluster)),
                              FAT12_SECTOR_SIZE / sizeof(struct fat12_dirent), output, capacity);
}

fat12_u8 fat12_read_path(const char *path, fat12_u8 *output, fat12_u32 capacity, fat12_u32 *size) {
    struct fat12_dirent entry;
    const fat12_u8 *fat;
    fat12_u32 copied = 0;
    fat12_u32 remaining;
    fat12_u16 cluster;
    if (output == (fat12_u8 *)0 || size == (fat12_u32 *)0 ||
        !fat12_path_entry(path, &entry) || (entry.attributes & FAT12_ATTR_DIRECTORY) != 0 ||
        entry.size > capacity) return 0;
    fat = fat_table(0);
    remaining = entry.size;
    cluster = entry.first_cluster;
    while (remaining > 0 && cluster >= 2 && cluster <= FAT12_MAX_CLUSTER) {
        fat12_u32 chunk = remaining > FAT12_SECTOR_SIZE ? FAT12_SECTOR_SIZE : remaining;
        copy_bytes(output + copied, volume + cluster_offset(cluster), chunk);
        copied += chunk;
        remaining -= chunk;
        if (remaining == 0) break;
        cluster = fat_get(fat, cluster);
    }
    if (remaining != 0) return 0;
    *size = entry.size;
    return 1;
}

fat12_u8 fat12_is_directory(const char *name) {
    fat12_u8 short_name[11];
    struct fat12_dirent *entry;
    if (!mounted || !make_short_name(name, short_name)) return 0;
    entry = fat12_find_root_entry(short_name);
    return entry != (struct fat12_dirent *)0 &&
        (entry->attributes & FAT12_ATTR_DIRECTORY) != 0;
}

fat12_u8 fat12_make_directory(const char *name) {
    fat12_u8 short_name[11];
    fat12_u8 *fat;
    struct fat12_dirent *entry;
    fat12_u16 cluster;
    if (!mounted || !make_short_name(name, short_name)) return 0;
    entry = fat12_find_root_entry(short_name);
    if (entry != (struct fat12_dirent *)0) {
        return (entry->attributes & FAT12_ATTR_DIRECTORY) != 0;
    }
    fat = fat_table(0);
    cluster = find_free_cluster(fat);
    if (cluster == 0) return 0;
    fat_set(fat, cluster, FAT12_EOC);
    zero_bytes(volume + cluster_offset(cluster), FAT12_SECTOR_SIZE);
    struct fat12_dirent *dot = (struct fat12_dirent *)(volume + cluster_offset(cluster));
    for (fat12_u32 byte = 0; byte < sizeof(dot->name); byte++) dot->name[byte] = ' ';
    dot->name[0] = '.';
    dot->attributes = FAT12_ATTR_DIRECTORY;
    dot->first_cluster = cluster;
    struct fat12_dirent *parent = dot + 1;
    for (fat12_u32 byte = 0; byte < sizeof(parent->name); byte++) parent->name[byte] = ' ';
    parent->name[0] = '.';
    parent->name[1] = '.';
    parent->attributes = FAT12_ATTR_DIRECTORY;
    parent->first_cluster = 0;
    fat12_u32 root_offset = (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
    for (fat12_u32 index = 0; index < FAT12_ROOT_ENTRIES; index++) {
        struct fat12_dirent *candidate = (struct fat12_dirent *)(volume + root_offset + index * sizeof(struct fat12_dirent));
        if (candidate->name[0] == 0x00 || candidate->name[0] == 0xe5) {
            copy_bytes(candidate->name, short_name, sizeof(candidate->name));
            candidate->attributes = FAT12_ATTR_DIRECTORY;
            candidate->first_cluster = cluster;
            candidate->size = 0;
            root_entries++;
            for (fat12_u32 copy = 1; copy < FAT12_FAT_COUNT; copy++) {
                copy_bytes(fat_table(copy), fat, FAT12_SECTORS_PER_FAT * FAT12_SECTOR_SIZE);
            }
            last_allocated_clusters = 1;
            return 1;
        }
    }
    fat_set(fat, cluster, FAT12_FREE);
    return 0;
}

fat12_u32 fat12_write_file(const char *name, const fat12_u8 *data, fat12_u32 size) {
    fat12_u8 short_name[11];
    fat12_u8 replacing = 0;
    if (!mounted || !make_short_name(name, short_name) || size > (FAT12_MAX_CLUSTER - 1) * FAT12_SECTOR_SIZE) {
        return 0;
    }
    fat12_u8 *fat = fat_table(0);
    fat12_u32 root_offset = (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
    struct fat12_dirent *entry = (struct fat12_dirent *)slab_alloc(&fat12_dirent_slab_cache);
    struct fat12_dirent *entry_slot = (struct fat12_dirent *)0;
    if (entry == (struct fat12_dirent *)0) {
        return 0;
    }
    for (fat12_u32 index = 0; index < FAT12_ROOT_ENTRIES; index++) {
        struct fat12_dirent *candidate = (struct fat12_dirent *)(volume + root_offset + index * sizeof(struct fat12_dirent));
        fat12_u8 same_name = 1;
        for (fat12_u32 byte = 0; byte < sizeof(short_name); byte++) {
            if (candidate->name[byte] != short_name[byte]) same_name = 0;
        }
        if (candidate->name[0] != 0x00 && candidate->name[0] != 0xe5 && same_name) {
            entry_slot = candidate;
            replacing = 1;
            break;
        }
        if (candidate->name[0] == 0x00 || candidate->name[0] == 0xe5) {
            entry_slot = candidate;
            break;
        }
    }
    if (entry_slot == (struct fat12_dirent *)0) {
        slab_free(&fat12_dirent_slab_cache, entry);
        return 0;
    }

    if (replacing) {
        fat12_u16 cluster = entry_slot->first_cluster;
        while (cluster >= 2 && cluster <= FAT12_MAX_CLUSTER) {
            fat12_u16 next = fat_get(fat, cluster);
            fat_set(fat, cluster, FAT12_FREE);
            if (next >= FAT12_EOC) break;
            cluster = next;
        }
    }

    fat12_u32 clusters_needed = (size + FAT12_SECTOR_SIZE - 1) / FAT12_SECTOR_SIZE;
    fat12_u16 first_cluster = 0;
    fat12_u16 previous_cluster = 0;
    fat12_u32 copied = 0;
    for (fat12_u32 index = 0; index < clusters_needed; index++) {
        fat12_u16 cluster = find_free_cluster(fat);
        if (cluster == 0) {
            slab_free(&fat12_dirent_slab_cache, entry);
            return 0;
        }
        if (first_cluster == 0) {
            first_cluster = cluster;
        }
        if (previous_cluster != 0) {
            fat_set(fat, previous_cluster, cluster);
        }
        fat_set(fat, cluster, FAT12_EOC);
        fat12_u32 chunk = size - copied;
        if (chunk > FAT12_SECTOR_SIZE) {
            chunk = FAT12_SECTOR_SIZE;
        }
        copy_bytes(volume + cluster_offset(cluster), data + copied, chunk);
        if (chunk < FAT12_SECTOR_SIZE) {
            zero_bytes(volume + cluster_offset(cluster) + chunk, FAT12_SECTOR_SIZE - chunk);
        }
        copied += chunk;
        previous_cluster = cluster;
    }
    for (fat12_u32 copy = 1; copy < FAT12_FAT_COUNT; copy++) {
        copy_bytes(fat_table(copy), fat, FAT12_SECTORS_PER_FAT * FAT12_SECTOR_SIZE);
    }
    copy_bytes(entry->name, short_name, sizeof(entry->name));
    entry->attributes = FAT12_ATTR_ARCHIVE;
    entry->first_cluster = first_cluster;
    entry->size = size;
    copy_bytes((fat12_u8 *)entry_slot, (const fat12_u8 *)entry, sizeof(struct fat12_dirent));
    slab_free(&fat12_dirent_slab_cache, entry);
    if (!replacing) root_entries++;
    last_allocated_clusters = clusters_needed;
    return clusters_needed;
}

static fat12_u32 fat12_write_cluster_file(fat12_u16 directory_cluster, const char *name,
                                           const fat12_u8 *data, fat12_u32 size) {
    fat12_u8 short_name[11];
    fat12_u8 replacing = 0;
    struct fat12_dirent *entries;
    struct fat12_dirent *slot = (struct fat12_dirent *)0;
    if (!make_short_name(name, short_name) || size > (FAT12_MAX_CLUSTER - 1) * FAT12_SECTOR_SIZE) return 0;
    entries = (struct fat12_dirent *)(volume + cluster_offset(directory_cluster));
    for (fat12_u32 index = 0; index < FAT12_SECTOR_SIZE / sizeof(struct fat12_dirent); index++) {
        struct fat12_dirent *candidate = &entries[index];
        fat12_u8 same = 1;
        for (fat12_u32 byte = 0; byte < sizeof(short_name); byte++) {
            if (candidate->name[byte] != short_name[byte]) same = 0;
        }
        if (candidate->name[0] != 0x00 && candidate->name[0] != 0xe5 && same) {
            if ((candidate->attributes & FAT12_ATTR_DIRECTORY) != 0) return 0;
            slot = candidate;
            replacing = 1;
            break;
        }
        if (candidate->name[0] == 0x00 || candidate->name[0] == 0xe5) slot = candidate;
    }
    if (slot == (struct fat12_dirent *)0) return 0;
    fat12_u8 *fat = fat_table(0);
    fat12_u16 old_first = replacing ? slot->first_cluster : 0;
    fat12_u32 needed = (size + FAT12_SECTOR_SIZE - 1) / FAT12_SECTOR_SIZE;
    fat12_u16 first = 0;
    fat12_u16 previous = 0;
    fat12_u32 copied = 0;
    for (fat12_u32 index = 0; index < needed; index++) {
        fat12_u16 cluster = find_free_cluster(fat);
        if (cluster == 0) {
            fat12_u16 rollback = first;
            while (rollback >= 2 && rollback <= FAT12_MAX_CLUSTER) {
                fat12_u16 next = fat_get(fat, rollback);
                fat_set(fat, rollback, FAT12_FREE);
                if (next >= FAT12_EOC) break;
                rollback = next;
            }
            return 0;
        }
        if (first == 0) first = cluster;
        if (previous != 0) fat_set(fat, previous, cluster);
        fat_set(fat, cluster, FAT12_EOC);
        fat12_u32 chunk = size - copied;
        if (chunk > FAT12_SECTOR_SIZE) chunk = FAT12_SECTOR_SIZE;
        copy_bytes(volume + cluster_offset(cluster), data + copied, chunk);
        if (chunk < FAT12_SECTOR_SIZE) zero_bytes(volume + cluster_offset(cluster) + chunk,
                                                   FAT12_SECTOR_SIZE - chunk);
        copied += chunk;
        previous = cluster;
    }
    if (old_first >= 2 && old_first <= FAT12_MAX_CLUSTER) {
        fat12_u16 old = old_first;
        while (old >= 2 && old <= FAT12_MAX_CLUSTER) {
            fat12_u16 next = fat_get(fat, old);
            fat_set(fat, old, FAT12_FREE);
            if (next >= FAT12_EOC) break;
            old = next;
        }
    }
    copy_bytes(slot->name, short_name, sizeof(slot->name));
    slot->attributes = FAT12_ATTR_ARCHIVE;
    slot->first_cluster = first;
    slot->size = size;
    for (fat12_u32 copy = 1; copy < FAT12_FAT_COUNT; copy++) {
        copy_bytes(fat_table(copy), fat, FAT12_SECTORS_PER_FAT * FAT12_SECTOR_SIZE);
    }
    last_allocated_clusters = needed;
    return needed;
}

fat12_u32 fat12_write_path(const char *path, const fat12_u8 *data, fat12_u32 size) {
    char directory[13];
    char leaf[13];
    fat12_u8 directory_name[11];
    struct fat12_dirent *entry;
    fat12_u32 start = 0;
    fat12_u32 length = 0;
    fat12_u32 leaf_length = 0;
    if (!mounted || path == (const char *)0) return 0;
    while (path[start] == '/') start++;
    while (path[start + length] != '\0' && path[start + length] != '/') length++;
    if (path[start + length] == '\0') return fat12_write_file(path + start, data, size);
    if (length == 0 || length > 12) return 0;
    for (fat12_u32 index = 0; index < length; index++) directory[index] = path[start + index];
    directory[length] = '\0';
    const char *leaf_source = path + start + length + 1;
    while (leaf_source[leaf_length] != '\0') leaf_length++;
    if (leaf_length == 0 || leaf_length > 12) return 0;
    for (fat12_u32 index = 0; index < leaf_length; index++) leaf[index] = leaf_source[index];
    leaf[leaf_length] = '\0';
    if (!make_short_name(directory, directory_name)) return 0;
    entry = fat12_find_root_entry(directory_name);
    if (entry == (struct fat12_dirent *)0 || (entry->attributes & FAT12_ATTR_DIRECTORY) == 0) return 0;
    return fat12_write_cluster_file(entry->first_cluster, leaf, data, size);
}

fat12_u32 fat12_free_clusters(void) {
    const fat12_u8 *fat = fat_table(0);
    fat12_u32 free = 0;
    for (fat12_u16 cluster = 2; cluster <= FAT12_MAX_CLUSTER; cluster++) {
        if (fat_get(fat, cluster) == FAT12_FREE) {
            free++;
        }
    }
    return free;
}

fat12_u32 fat12_last_allocated_clusters(void) {
    return last_allocated_clusters;
}

const fat12_u8 *fat12_volume(void) {
    return volume;
}

fat12_u32 fat12_volume_sectors(void) {
    return FAT12_TOTAL_SECTORS;
}

fat12_u8 *fat12_volume_buffer(void) {
    return volume;
}

fat12_u8 fat12_read_file(const char *name, fat12_u8 *output, fat12_u32 capacity, fat12_u32 *size) {
    fat12_u8 short_name[11];
    if (!mounted || !make_short_name(name, short_name)) {
        return 0;
    }
    fat12_u32 root_offset = (FAT12_RESERVED_SECTORS + FAT12_FAT_COUNT * FAT12_SECTORS_PER_FAT) * FAT12_SECTOR_SIZE;
    struct fat12_dirent *entry = (struct fat12_dirent *)slab_alloc(&fat12_dirent_slab_cache);
    if (entry == (struct fat12_dirent *)0) {
        return 0;
    }
    for (fat12_u32 index = 0; index < FAT12_ROOT_ENTRIES; index++) {
        struct fat12_dirent *candidate = (struct fat12_dirent *)(volume + root_offset + index * sizeof(struct fat12_dirent));
        fat12_u8 matches = 1;
        for (fat12_u32 character = 0; character < sizeof(candidate->name); character++) {
            if (candidate->name[character] != short_name[character]) {
                matches = 0;
                break;
            }
        }
        if (matches) {
            copy_bytes((fat12_u8 *)entry, (const fat12_u8 *)candidate, sizeof(struct fat12_dirent));
            break;
        }
    }
    if (entry->name[0] == 0 || entry->size > capacity) {
        slab_free(&fat12_dirent_slab_cache, entry);
        return 0;
    }
    const fat12_u8 *fat = fat_table(0);
    fat12_u32 copied = 0;
    fat12_u32 remaining = entry->size;
    fat12_u16 cluster = entry->first_cluster;
    while (remaining > 0 && cluster >= 2 && cluster <= FAT12_MAX_CLUSTER) {
        fat12_u32 chunk = remaining > FAT12_SECTOR_SIZE ? FAT12_SECTOR_SIZE : remaining;
        copy_bytes(output + copied, volume + cluster_offset(cluster), chunk);
        copied += chunk;
        remaining -= chunk;
        if (remaining == 0) {
            break;
        }
        cluster = fat_get(fat, cluster);
    }
    if (remaining != 0) {
        slab_free(&fat12_dirent_slab_cache, entry);
        return 0;
    }
    *size = entry->size;
    slab_free(&fat12_dirent_slab_cache, entry);
    return 1;
}
