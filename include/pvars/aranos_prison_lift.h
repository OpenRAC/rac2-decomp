#ifndef PVARS_ARANOS_PRISON_LIFT_H
#define PVARS_ARANOS_PRISON_LIFT_H

#include "structs/moby_blocks.h"

/*
 * Class 2789.
 * Its update: lift_update_l14.
 */
typedef struct AranosPrisonLiftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 upper_z;
    /* 0x68 */ f32 lower_z;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 sound;
    /* 0x78 */ f32 speed;
    /* 0x7C */ f32 acceleration;
    /* 0x80 */ f32 middle_z;
    /* 0x84 */ s32 only_for_clank;
    /* 0x88 */ s32 cuboid_index;
    /* 0x8C */ u8 pad_8C[0x4];
} AranosPrisonLiftVars;

typedef char AranosPrisonLiftVarsSizeCheck[(sizeof(AranosPrisonLiftVars) == 0x90) ? 1 : -1];

#endif /* PVARS_ARANOS_PRISON_LIFT_H */
