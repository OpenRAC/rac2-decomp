#ifndef GLOBALS_SHOOTER_MOUNT_ENTRY_H
#define GLOBALS_SHOOTER_MOUNT_ENTRY_H
#include "common.h"

/* One entry of g_shooter_mount_table: 0x80 byte entries. */
typedef struct ShooterMountEntry {
    /* 0x000 */ u8 pad_000[0x34];
    /* 0x034 */ f32 unk_034;
    /* 0x038 */ f32 unk_038;
    /* 0x03C */ u8 rest[68];
} ShooterMountEntry;

#endif
