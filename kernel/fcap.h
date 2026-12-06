#ifndef FADAL_CAPABILITY_H
#define FADAL_CAPABILITY_H

typedef unsigned char fcap_u8;
typedef unsigned int fcap_u32;

enum fcap_id {
    FCAP_CPU = 0,
    FCAP_MEMORY,
    FCAP_ATA,
    FCAP_RTL8139,
    FCAP_VGA,
    FCAP_PS2,
    FCAP_COUNT
};

enum fcap_state {
    FCAP_ABSENT = 0,
    FCAP_DETECTED = 1,
    FCAP_INITIALIZED = 2,
    FCAP_READY = 3,
    FCAP_DEGRADED = 4
};

#define FCAP_CLASS_COMPUTE 1
#define FCAP_CLASS_STORAGE 2
#define FCAP_CLASS_NETWORK 3
#define FCAP_CLASS_DISPLAY 4
#define FCAP_CLASS_INPUT 5
#define FCAP_BUS_CPU 1
#define FCAP_BUS_MMIO 2
#define FCAP_BUS_IOPORT 3
#define FCAP_PERMISSION_READ 0x01u
#define FCAP_PERMISSION_WRITE 0x02u
#define FCAP_PERMISSION_CONFIGURE 0x04u
#define FCAP_PERMISSION_TRANSMIT 0x08u
#define FCAP_PERMISSION_RECEIVE 0x10u

void fcap_init(void);
fcap_u8 fcap_set_state(enum fcap_id id, enum fcap_state state, fcap_u32 evidence);
enum fcap_state fcap_get_state(enum fcap_id id);
fcap_u32 fcap_count(void);
fcap_u32 fcap_ready_count(void);
fcap_u8 fcap_self_test(void);

#endif
