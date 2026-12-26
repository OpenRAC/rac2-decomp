#ifndef GLOBALS_RACER_TRAIL_ENTRY_H
#define GLOBALS_RACER_TRAIL_ENTRY_H
#include "common.h"

/* One entry of g_racer_trail_pool: 140 trail records (was gRacerTrailPool). */
typedef struct RacerTrailEntry {
    /* 0x000 */ f32 points[8][4];
    /* 0x080 */ f32 velocities[8][4];
    /* 0x100 */ f32 origin[4];
    /* 0x110 */ f32 *offset;
    /* 0x114 */ f32 *impulse;
    /* 0x118 */ s16 ages[8];
    /* 0x128 */ s16 landed[8];
    /* 0x138 */ s32 count;
    /* 0x13C */ s32 lifetime;
    /* 0x140 */ u32 colour;
    /* 0x144 */ s32 active;
    /* 0x148 */ char *owner;
    /* 0x14C */ u8 pad_14C[0x4];
} RacerTrailEntry;

#endif
