#ifndef GLOBALS_GUARD_ZONE_H
#define GLOBALS_GUARD_ZONE_H
#include "common.h"

/* The record of g_guard_zone: GuardZone struct. */
typedef struct GuardZone {
    /* 0x000 */ s32 mode;
    /* 0x004 */ u8 pad_004[0x8];
    /* 0x00C */ s32 kind;
    /* 0x010 */ u8 pad_010[0x18];
    /* 0x028 */ f32 low;
    /* 0x02C */ u8 pad_02C[0xC];
    /* 0x038 */ f32 high;
} GuardZone;

#endif
