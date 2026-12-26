#ifndef PVARS_ANT_RING_H
#define PVARS_ANT_RING_H

#include "common.h"

/*
 * Class 2452 (MOBY_CLASS_ANT_RING).
 * Its update: ant_ring_update.
 */
typedef struct AntRingVars {
    /* 0x00 */ s32 active;
    /* 0x04 */ f32 turn_speed;
    /* 0x08 */ s32 sound;
    /* 0x0C */ u8 pad_0C[0x4];
} AntRingVars;

typedef char AntRingVarsSizeCheck[(sizeof(AntRingVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ANT_RING_H */
