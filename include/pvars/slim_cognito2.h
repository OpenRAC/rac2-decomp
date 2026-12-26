#ifndef PVARS_SLIM_COGNITO2_H
#define PVARS_SLIM_COGNITO2_H

#include "common.h"

/*
 * Class 3597 (MOBY_CLASS_SLIM_COGNITO_SHIP).
 * Its update: slim_cognito_ship_update.
 */
typedef struct SlimCognito2Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x1C];
} SlimCognito2Vars;

typedef char SlimCognito2VarsSizeCheck[(sizeof(SlimCognito2Vars) == 0x30) ? 1 : -1];

#endif /* PVARS_SLIM_COGNITO2_H */
