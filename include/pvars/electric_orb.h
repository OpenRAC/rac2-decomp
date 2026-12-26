#ifndef PVARS_ELECTRIC_ORB_H
#define PVARS_ELECTRIC_ORB_H

#include "common.h"

/*
 * Class 4886.
 * Its update: electric_orb_update.
 */
typedef struct ElectricOrbVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 rgb;
    /* 0x08 */ f32 angle;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 alpha_bits;
    /* 0x14 */ s32 intensity;
} ElectricOrbVars;

#endif /* PVARS_ELECTRIC_ORB_H */
