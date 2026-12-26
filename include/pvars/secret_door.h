#ifndef PVARS_SECRET_DOOR_H
#define PVARS_SECRET_DOOR_H

#include "common.h"

/*
 * Class 4057 (MOBY_CLASS_SECRET_DOOR).
 * Its update: secret_door_update.
 */
typedef struct SecretDoorVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x1C];
} SecretDoorVars;

typedef char SecretDoorVarsSizeCheck[(sizeof(SecretDoorVars) == 0x50) ? 1 : -1];

#endif /* PVARS_SECRET_DOOR_H */
