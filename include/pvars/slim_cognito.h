#ifndef PVARS_SLIM_COGNITO_H
#define PVARS_SLIM_COGNITO_H

#include "common.h"

/* Moby.state */
enum SlimCognitoState {
    SLIM_BUTTON_WAITS = 1,
    SLIM_BUTTON_IS_PRESSED = 2,
    SLIM_BUTTON_IS_DONE = 3
};

/*
 * Class 3548 (MOBY_CLASS_SLIM_COGNITO_BUTTON).
 * Its update: slim_cognito_button_update.
 */
typedef struct SlimCognitoVars {
    /* 0x00 */ s32 is_pressed;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 linked_moby;
    /* 0x0C */ s32 cuboid_index_0C;
    /* 0x10 */ f32 camera_turn;
    /* 0x14 */ s32 link_index;
    /* 0x18 */ u8 pad_18[0x8];
} SlimCognitoVars;

typedef char SlimCognitoVarsSizeCheck[(sizeof(SlimCognitoVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SLIM_COGNITO_H */
