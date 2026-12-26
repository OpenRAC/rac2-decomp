#ifndef GLOBALS_RING_ENTRY_H
#define GLOBALS_RING_ENTRY_H
#include "common.h"

/* One entry of g_ring_table: Ring[10] active/age. */
typedef struct RingEntry {
    /* 0x000 */ s32 time;
    /* 0x004 */ s16 counter;
    /* 0x006 */ s16 delay;
    /* 0x008 */ s16 active;
    /* 0x00A */ s16 unk_00A;
} RingEntry;

#endif
