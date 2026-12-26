#ifndef PVARS_STEERED_H
#define PVARS_STEERED_H

#include "common.h"

/*
 * Class 1951.
 * Its update: UpdateSteeredMoby.
 */
typedef struct SteeredVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x24];
    /* 0x40 */ s32 timer;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ f32 speed;
    /* 0x50 */ u8 pad_50[0x4];
    /* 0x54 */ f32 unk_54;
} SteeredVars;

#endif /* PVARS_STEERED_H */
