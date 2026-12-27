#ifndef GLOBALS_PART_TRAIL_ENTRY_ENTRY_H
#define GLOBALS_PART_TRAIL_ENTRY_ENTRY_H
#include "common.h"
#include "structs/vector.h"

struct Moby;

/* One entry of g_part_trail_entry_table. */
typedef struct PartTrailEntryEntry {
    /* 0x000 */ VecQuad unk_000;
    /* 0x010 */ VecQuad unk_010;
    /* 0x020 */ f32 life;
    /* 0x024 */ struct Moby *owner;
    /* 0x028 */ u8 pad_028[0x8];
} PartTrailEntryEntry;

#endif
