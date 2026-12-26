#ifndef GLOBALS_LINKED_MOBY_ENTRY_H
#define GLOBALS_LINKED_MOBY_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_linked_moby_table: indexed by link shifted 7. */
typedef struct LinkedMobyEntry {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ VecQuad pos;
    /* 0x040 */ u8 pad_040[0x30];
    /* 0x070 */ VecQuad rot;
} LinkedMobyEntry;

#endif
