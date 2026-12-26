#ifndef GLOBALS_GLOW_RING_ENTRY_H
#define GLOBALS_GLOW_RING_ENTRY_H
#include "common.h"

/* One entry of g_glow_ring_entries: 48 byte entries. */
typedef struct GlowRingEntry {
    /* 0x000 */ f32 base[4];
    /* 0x010 */ char *owner;
    /* 0x014 */ f32 scale;
    /* 0x018 */ s32 step;
    /* 0x01C */ s32 steps;
    /* 0x020 */ f32 size;
    /* 0x024 */ f32 angle;
    /* 0x028 */ f32 sign;
    /* 0x02C */ f32 one;
} GlowRingEntry;

#endif
