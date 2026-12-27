#ifndef GLOBALS_TARGET_COUNTERS_H
#define GLOBALS_TARGET_COUNTERS_H
#include "common.h"

/* The record of g_hud_texture_pair_table_l03: TargetCounters struct. */
typedef struct TargetCounters {
    /* 0x000 */ s32 unk_000[3];
    /* 0x00C */ u16 near_player;
    /* 0x00E */ u16 active;
    /* 0x010 */ u16 near_bridgebots;
    /* 0x012 */ u16 near_hammerbots;
    /* 0x014 */ u16 near_liftbots;
} TargetCounters;

#endif
