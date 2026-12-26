#ifndef GLOBALS_SKY_ENTRY_H
#define GLOBALS_SKY_ENTRY_H
#include "common.h"

/* One entry of g_sky_records, g_sky_records_end: Record20 array. */
typedef struct SkyEntry {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010[4];
} SkyEntry;

#endif
