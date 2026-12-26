#ifndef PVARS_MEGATURRET_H
#define PVARS_MEGATURRET_H

#include "common.h"

struct Moby;

/*
 * Class 4967 (MOBY_CLASS_MEGATURRET).
 * Its update: megaturret_update.
 */
typedef struct MegaturretVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 barrel_offset[4];
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 d_001aec68;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x8];
    /* 0x50 */ s32 recoil_frames;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 recoil;
    /* 0x60 */ s32 shot_delay;
    /* 0x64 */ struct Moby *target;
    /* 0x68 */ s32 damage;
} MegaturretVars;

#endif /* PVARS_MEGATURRET_H */
