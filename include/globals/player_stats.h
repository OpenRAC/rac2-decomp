#ifndef GLOBALS_PLAYER_STATS_H
#define GLOBALS_PLAYER_STATS_H
#include "common.h"

/* The record of g_player_stats: stats word array. */
typedef struct PlayerStats {
    /* 0x000 */ u8 unk_000[10];
    /* 0x00A */ u8 enabled;
    /* 0x00B */ u8 has_double_bolts_2;
    /* 0x00C */ s32 earned;
    /* 0x010 */ s32 reserve;
    /* 0x014 */ s32 extra;
    /* 0x018 */ u8 pad_018[0x4];
    /* 0x01C */ s32 pending_bolts;
    /* 0x020 */ u8 pad_020[0x12];
    /* 0x032 */ u8 multiplier;
    /* 0x033 */ u8 count;
    /* 0x034 */ u8 pad_034[0x45];
    /* 0x079 */ u8 once;
} PlayerStats;

#endif
