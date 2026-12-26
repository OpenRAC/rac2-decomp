#ifndef PVARS_PULSING_LIGHT_H
#define PVARS_PULSING_LIGHT_H

#include "common.h"

struct Moby;

/*
 * Class 658.
 * Its update: pulsing_l09_light_update.
 */
typedef struct PulsingLightVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 pad_2B[0x1];
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ s8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ struct Moby *attached_moby;
    /* 0x38 */ u8 pad_38[0x48];
} PulsingLightVars;

typedef char PulsingLightVarsSizeCheck[(sizeof(PulsingLightVars) == 0x80) ? 1 : -1];

#endif /* PVARS_PULSING_LIGHT_H */
