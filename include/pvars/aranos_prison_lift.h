#ifndef PVARS_ARANOS_PRISON_LIFT_H
#define PVARS_ARANOS_PRISON_LIFT_H

#include "structs/moby_blocks.h"

/*
 * Class 2789.
 * Its update: lift_l14_update.
 */
typedef struct AranosPrisonLiftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 sound;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 acceleration;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 cuboid_index;
    /* 0x8C */ u8 pad_8C[0x4];
} AranosPrisonLiftVars;

typedef char AranosPrisonLiftVarsSizeCheck[(sizeof(AranosPrisonLiftVars) == 0x90) ? 1 : -1];

#endif /* PVARS_ARANOS_PRISON_LIFT_H */
