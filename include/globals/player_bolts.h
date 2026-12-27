#ifndef GLOBALS_PLAYER_BOLTS_H
#define GLOBALS_PLAYER_BOLTS_H
#include "common.h"

/* The record of g_player_bolts: the bolts, and what PlayerStats has 8 bytes later. */
typedef struct PlayerBolts {
    /* 0x000 */ s32 bolts;
    /* 0x004 */ s32 counter;
    /* 0x008 */ s32 max_health;
    /* 0x00C */ s32 item_slot;
    /* 0x010 */ u8 holds_wrench;
    /* 0x011 */ u8 has_thruster_pack;
    /* 0x012 */ u8 challenge_mode_count;
    /* 0x013 */ u8 has_double_bolts;
    /* 0x014 */ s32 experience;
    /* 0x018 */ s32 missed_experience;
    /* 0x01C */ s32 missed_bolts;
    /* 0x020 */ s16 armor;
    /* 0x022 */ s16 crystals;
    /* 0x024 */ s32 moonstones;
    /* 0x028 */ s8 unk_028[18];
    /* 0x03A */ u8 multiplier;
    /* 0x03B */ u8 multiplier_kills;
    /* 0x03C */ s32 unk_03C;
    /* 0x040 */ u8 pad_040[0xB8];
    /* 0x0F8 */ s32 ship_parts_shown;
    /* 0x0FC */ u8 pad_0FC[0x11];
    /* 0x10D */ u8 has_swingshot;
} PlayerBolts;

#endif
