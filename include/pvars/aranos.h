#ifndef PVARS_ARANOS_H
#define PVARS_ARANOS_H

#include "common.h"

/*
 * Class 3859.
 * Its update: aranos_controller_update.
 */
typedef struct AranosVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 first_moby;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ s32 second_moby;
    /* 0x24 */ s32 first_part;
    /* 0x28 */ s32 first_part_2;
    /* 0x2C */ f32 first_angle;
    /* 0x30 */ s32 second_part;
    /* 0x34 */ s32 second_part_2;
    /* 0x38 */ f32 second_angle;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 extra_moby;
    /* 0x44 */ s32 extra_moby_2;
    /* 0x48 */ u8 pad_48[0x8];
} AranosVars;

typedef char AranosVarsSizeCheck[(sizeof(AranosVars) == 0x50) ? 1 : -1];

#endif /* PVARS_ARANOS_H */
