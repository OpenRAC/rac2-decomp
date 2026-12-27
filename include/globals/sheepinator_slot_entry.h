#ifndef GLOBALS_SHEEPINATOR_SLOT_ENTRY_H
#define GLOBALS_SHEEPINATOR_SLOT_ENTRY_H
#include "common.h"

struct Moby;

/* One entry of g_sheepinator_slot_table: five slots word_00 object. */
typedef struct SheepinatorSlotEntry {
    /* 0x000 */ struct Moby *moby;
    /* 0x004 */ u32 unk_004;
    /* 0x008 */ u32 unk_008;
    /* 0x00C */ u32 word_0_c;
} SheepinatorSlotEntry;

#endif
