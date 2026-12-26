#ifndef GLOBALS_SCENE_PLAYED_BITS_H
#define GLOBALS_SCENE_PLAYED_BITS_H
#include "common.h"

/* The record of g_scene_played_bits: one bit for each scene; scene_start_sequence_for_state and the scene triggers set it, missions test it. */
typedef struct ScenePlayedBits {
    /* 0x000 */ u32 unk_000;
    /* 0x004 */ u8 pad_004[0x14];
    /* 0x018 */ u32 unk_018;
    /* 0x01C */ u32 unk_01C;
    /* 0x020 */ u8 pad_020[0x30];
    /* 0x050 */ s32 flags[2];
    /* 0x058 */ u8 pad_058[0x4];
    /* 0x05C */ s32 state;
    /* 0x060 */ s32 flags_060;
    /* 0x064 */ u8 pad_064[0x2C];
    /* 0x090 */ u32 flags_90;
    /* 0x094 */ u32 unk_094;
    /* 0x098 */ u32 flags_98;
    /* 0x09C */ u8 pad_09C[0xC];
    /* 0x0A8 */ u32 unk_0A8;
    /* 0x0AC */ u32 fac;
    /* 0x0B0 */ u32 unk_0B0;
} ScenePlayedBits;

#endif
