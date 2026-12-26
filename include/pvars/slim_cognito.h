#ifndef PVARS_SLIM_COGNITO_H
#define PVARS_SLIM_COGNITO_H

#include "common.h"

/*
 * Class 3548 (MOBY_CLASS_SLIM_COGNITO_BUTTON).
 * Its update: slim_cognito_button_update.
 */
typedef struct SlimCognitoVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 link_index;
    /* 0x18 */ u8 pad_18[0x8];
} SlimCognitoVars;

typedef char SlimCognitoVarsSizeCheck[(sizeof(SlimCognitoVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SLIM_COGNITO_H */
