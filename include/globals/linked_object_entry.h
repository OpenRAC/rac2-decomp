#ifndef GLOBALS_LINKED_OBJECT_ENTRY_H
#define GLOBALS_LINKED_OBJECT_ENTRY_H
#include "common.h"

/* One entry of g_linked_object_table: entries position rotation. */
typedef struct LinkedObjectEntry {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ u8 middle[48];
    /* 0x070 */ f32 rotation[4];
} LinkedObjectEntry;

#endif
