#include "fcap.h"

struct fcap_record {
    const char *name;
    fcap_u8 class_id;
    fcap_u8 bus;
    fcap_u8 state;
    fcap_u32 permissions;
    fcap_u32 evidence;
};

static struct fcap_record records[FCAP_COUNT] = {
    {"cpu", FCAP_CLASS_COMPUTE, FCAP_BUS_CPU, FCAP_ABSENT,
     FCAP_PERMISSION_READ | FCAP_PERMISSION_CONFIGURE, 0},
    {"memory", FCAP_CLASS_COMPUTE, FCAP_BUS_MMIO, FCAP_ABSENT,
     FCAP_PERMISSION_READ | FCAP_PERMISSION_WRITE | FCAP_PERMISSION_CONFIGURE, 0},
    {"ata", FCAP_CLASS_STORAGE, FCAP_BUS_IOPORT, FCAP_ABSENT,
     FCAP_PERMISSION_READ | FCAP_PERMISSION_WRITE, 0},
    {"rtl8139", FCAP_CLASS_NETWORK, FCAP_BUS_IOPORT, FCAP_ABSENT,
     FCAP_PERMISSION_READ | FCAP_PERMISSION_CONFIGURE |
     FCAP_PERMISSION_TRANSMIT | FCAP_PERMISSION_RECEIVE, 0},
    {"vga", FCAP_CLASS_DISPLAY, FCAP_BUS_MMIO, FCAP_ABSENT,
     FCAP_PERMISSION_WRITE, 0},
    {"ps2", FCAP_CLASS_INPUT, FCAP_BUS_IOPORT, FCAP_ABSENT,
     FCAP_PERMISSION_READ | FCAP_PERMISSION_CONFIGURE, 0}
};

static fcap_u8 valid_id(enum fcap_id id) {
    return id >= FCAP_CPU && id < FCAP_COUNT;
}

static fcap_u8 valid_transition(enum fcap_state old_state, enum fcap_state new_state) {
    if (new_state == FCAP_DEGRADED) return 1;
    if (old_state == FCAP_ABSENT && new_state == FCAP_DETECTED) return 1;
    if (old_state == FCAP_DETECTED && new_state == FCAP_INITIALIZED) return 1;
    if (old_state == FCAP_INITIALIZED && new_state == FCAP_READY) return 1;
    return old_state == new_state;
}

void fcap_init(void) {
    fcap_u32 index;
    for (index = 0; index < FCAP_COUNT; index++) {
        records[index].state = FCAP_DETECTED;
        records[index].evidence = 0;
    }
}

fcap_u8 fcap_set_state(enum fcap_id id, enum fcap_state state, fcap_u32 evidence) {
    if (!valid_id(id) || state > FCAP_DEGRADED || !valid_transition(records[id].state, state)) return 0;
    records[id].state = (fcap_u8)state;
    records[id].evidence = evidence;
    return 1;
}

enum fcap_state fcap_get_state(enum fcap_id id) {
    if (!valid_id(id)) return FCAP_ABSENT;
    return (enum fcap_state)records[id].state;
}

fcap_u32 fcap_count(void) {
    return FCAP_COUNT;
}

fcap_u32 fcap_ready_count(void) {
    fcap_u32 index;
    fcap_u32 ready = 0;
    for (index = 0; index < FCAP_COUNT; index++) ready += records[index].state == FCAP_READY;
    return ready;
}

fcap_u8 fcap_self_test(void) {
    fcap_u32 index;
    if (fcap_count() != FCAP_COUNT) return 0;
    for (index = 0; index < FCAP_COUNT; index++) {
        if (!records[index].name || !records[index].class_id || !records[index].bus ||
            !records[index].permissions || records[index].state > FCAP_DEGRADED) return 0;
    }
    if (!fcap_set_state(FCAP_CPU, FCAP_INITIALIZED, 0x43505531u) ||
        !fcap_set_state(FCAP_CPU, FCAP_READY, 0x43505532u) ||
        !fcap_set_state(FCAP_MEMORY, FCAP_INITIALIZED, 0x4d454d31u) ||
        !fcap_set_state(FCAP_MEMORY, FCAP_READY, 0x4d454d32u) ||
        !fcap_set_state(FCAP_ATA, FCAP_INITIALIZED, 0x41544131u) ||
        fcap_set_state(FCAP_RTL8139, FCAP_READY, 0x52544c31u)) return 0;
    return fcap_get_state(FCAP_CPU) == FCAP_READY &&
        fcap_get_state(FCAP_MEMORY) == FCAP_READY &&
        fcap_get_state(FCAP_ATA) == FCAP_INITIALIZED &&
        fcap_set_state(FCAP_CPU, FCAP_DETECTED, 0) == 0;
}
