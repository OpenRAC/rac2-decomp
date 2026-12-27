#ifndef PVARS_RING_OF_H
#define PVARS_RING_OF_H

#include "common.h"

/*
 * Class 2752.
 * Its update: ring_of_light_update.
 */
typedef struct RingOfVars {
    /* 0x000 */ u8 pad_000[0x200];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ s32 frames;
    /* 0x208 */ s32 timer_208;
    /* 0x20C */ s32 cuboid_index_20C;
    /* 0x210 */ f32 home[4];
    /* 0x220 */ s32 cuboid_index_220;
    /* 0x224 */ s32 handle;
    /* 0x228 */ u8 pad_228[0x8];
} RingOfVars;

typedef char RingOfVarsSizeCheck[(sizeof(RingOfVars) == 0x230) ? 1 : -1];

#endif /* PVARS_RING_OF_H */
