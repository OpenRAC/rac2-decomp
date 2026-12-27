#ifndef STRUCTS_LEVELS_JOBA_HUD_DRAW_CHALLENGE_H
#define STRUCTS_LEVELS_JOBA_HUD_DRAW_CHALLENGE_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaHudDraw2Vars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0x3C];
    /* 0x180 */ void *unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 elapsed_frames;
    /* 0x18C */ u8 pad_18C[0x64];
    /* 0x1F0 */ s16 unk_1F0;
    /* 0x1F2 */ s16 unk_1F2;
} JobaHudDraw2Vars;

#endif
