#ifndef GLOBALS_COLLISION_BOX_ENTRY_H
#define GLOBALS_COLLISION_BOX_ENTRY_H
#include "common.h"

/* One entry of g_cuboids_l08: entries of 128 bytes. */
typedef struct CollisionBoxEntry {
    /* 0x000 */ u8 bytes[128];
} CollisionBoxEntry;

#endif
