#ifndef PVARS_BOBBING_H
#define PVARS_BOBBING_H

#include "common.h"

/*
 * Class 2802.
 * Its update: bobbing_update.
 */
typedef struct BobbingVars {
    /* 0x00 */ f32 turn_speed;
    /* 0x04 */ f32 start_z;
    /* 0x08 */ f32 phase;
    /* 0x0C */ f32 phase_speed;
    /* 0x10 */ f32 height;
    /* 0x14 */ u8 pad_14[0xC];
} BobbingVars;

typedef char BobbingVarsSizeCheck[(sizeof(BobbingVars) == 0x20) ? 1 : -1];

#endif /* PVARS_BOBBING_H */
