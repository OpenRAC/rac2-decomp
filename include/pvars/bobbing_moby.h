#ifndef PVARS_BOBBING_MOBY_H
#define PVARS_BOBBING_MOBY_H

#include "common.h"

/*
 * Its update: bobbing_moby_update_l01.
 */
typedef struct BobbingMobyVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x44];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
} BobbingMobyVars;

#endif /* PVARS_BOBBING_MOBY_H */
