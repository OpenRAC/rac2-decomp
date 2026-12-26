#ifndef GLOBALS_PLAYER_BOLTS_H
#define GLOBALS_PLAYER_BOLTS_H
#include "common.h"

/* The record of g_player_bolts: spent as ten bolts (was gPlayerBolts). */
typedef struct PlayerBolts {
    /* 0x000 */ s32 bolts;
    /* 0x004 */ s32 counter;
    /* 0x008 */ u8 pad_008[0x8];
    /* 0x010 */ s16 unk_010;
    /* 0x012 */ u8 keep_progress_restart_count;
    /* 0x013 */ u8 unk_013;
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ s32 pending_bolts;
    /* 0x020 */ s16 level;
    /* 0x022 */ s16 unk_022;
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ s8 unk_028[18];
    /* 0x03A */ u8 unk_03A;
    /* 0x03B */ u8 unk_03B;
    /* 0x03C */ s32 unk_03C;
    /* 0x040 */ u8 pad_040[0xB8];
    /* 0x0F8 */ s32 last_item;
    /* 0x0FC */ u8 pad_0FC[0x11];
    /* 0x10D */ u8 map_data_set;
} PlayerBolts;

#endif
