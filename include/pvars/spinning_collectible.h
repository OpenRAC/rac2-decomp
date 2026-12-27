#ifndef PVARS_SPINNING_COLLECTIBLE_H
#define PVARS_SPINNING_COLLECTIBLE_H

#include "common.h"

/*
 * Class 4716.
 * Its update: spinning_collectible_update.
 */
typedef struct SpinningCollectibleVars {
    /* 0x00 */ s32 flag_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 base_position[4];
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 spin_z;
    /* 0x64 */ f32 spin_y;
    /* 0x68 */ f32 spin_x;
    /* 0x6C */ s32 idle_frames;
} SpinningCollectibleVars;

#endif /* PVARS_SPINNING_COLLECTIBLE_H */
