#ifndef PVARS_COMPANION_CARRIER_H
#define PVARS_COMPANION_CARRIER_H

#include "common.h"

struct Moby;

/*
 * Class 3718.
 * Its update: companion_carrier_update.
 */
typedef struct CompanionCarrierVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ struct Moby *child;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
} CompanionCarrierVars;

typedef char CompanionCarrierVarsSizeCheck[(sizeof(CompanionCarrierVars) == 0x20) ? 1 : -1];

#endif /* PVARS_COMPANION_CARRIER_H */
