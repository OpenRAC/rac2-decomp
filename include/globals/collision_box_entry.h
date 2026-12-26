#ifndef GLOBALS_COLLISION_BOX_ENTRY_H
#define GLOBALS_COLLISION_BOX_ENTRY_H
#include "common.h"

/* One entry of g_collision_box_table: entries of 128 bytes. */
typedef struct CollisionBoxEntry {
    /* 0x000 */ u8 unk_000[128];
} CollisionBoxEntry;

#endif
