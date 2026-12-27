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
    /* 0x14 */ f32 scale;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 moon_rocks;
    /* 0x24 */ s32 silvers;
    /* 0x28 */ s32 molten_rocks;
    /* 0x2C */ s32 clouds;
    /* 0x30 */ s32 lines;
    /* 0x34 */ s32 has_shell;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 attached_effect;
} ParentedExplosionVars;

#endif /* PVARS_PARENTED_EXPLOSION_H */
