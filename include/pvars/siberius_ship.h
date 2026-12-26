#ifndef PVARS_SIBERIUS_SHIP_H
#define PVARS_SIBERIUS_SHIP_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SiberiusShipVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x30];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x30];
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ s32 tie_group;
    /* 0xD0 */ s32 mode;
    /* 0xD4 */ s32 unk_D4;
    /* 0xD8 */ void *unk_D8;
    /* 0xDC */ u8 pad_DC[0x4];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ u8 pad_E4[0x10];
    /* 0xF4 */ void *unk_F4;
    /* 0xF8 */ void *target_F8;
    /* 0xFC */ void *unk_FC;
    /* 0x100 */ void *target_100;
    /* 0x104 */ u8 pad_104[0x18];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 pad_120[0x80];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ u8 pad_1A8[0x268];
    /* 0x410 */ void *unk_410;
    /* 0x414 */ void *unk_414;
    /* 0x418 */ u8 pad_418[0x1298];
    /* 0x16B0 */ s32 unk_16B0;
    /* 0x16B4 */ u8 pad_16B4[0x4];
    /* 0x16B8 */ f32 unk_16B8;
    /* 0x16BC */ s32 unk_16BC;
    /* 0x16C0 */ void *attachment;
    /* 0x16C4 */ f32 unk_16C4;
    /* 0x16C8 */ f32 unk_16C8;
    /* 0x16CC */ s32 sound_id;
} SiberiusShipVars;

#endif /* PVARS_SIBERIUS_SHIP_H */
