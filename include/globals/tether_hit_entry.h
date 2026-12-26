#ifndef GLOBALS_TETHER_HIT_ENTRY_H
#define GLOBALS_TETHER_HIT_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_hit_table: Hdr5. */
typedef struct TetherHitEntry {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherHitEntry;

#endif
