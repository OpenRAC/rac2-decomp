#ifndef PVARS_PARENTED_EXPLOSION_H
#define PVARS_PARENTED_EXPLOSION_H

#include "common.h"

/*
 * Class 5020.
 * Its update: parented_explosion_update.
 */
typedef struct ParentedExplosionVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad_06[0xE];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 attached_effect;
} ParentedExplosionVars;

#endif /* PVARS_PARENTED_EXPLOSION_H */
