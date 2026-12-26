#ifndef PVARS_SWEEPING_LASER_H
#define PVARS_SWEEPING_LASER_H

#include "common.h"

/*
 * Class 4450.
 * Its update: sweeping_laser_update.
 */
typedef struct SweepingLaserVars {
    /* 0x00 */ f32 start_position[4];
    /* 0x10 */ f32 target[4];
    /* 0x20 */ f32 velocity;
    /* 0x24 */ s32 sound;
    /* 0x28 */ s32 handle;
    /* 0x2C */ u8 pad_2C[0x4];
} SweepingLaserVars;

typedef char SweepingLaserVarsSizeCheck[(sizeof(SweepingLaserVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SWEEPING_LASER_H */
