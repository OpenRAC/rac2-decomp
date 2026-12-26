#ifndef PVARS_WARP_TRIGGER_H
#define PVARS_WARP_TRIGGER_H

#include "common.h"

/*
 * Class 4711.
 * Its update: warp_trigger_update.
 */
typedef struct WarpTriggerVars {
    /* 0x000 */ u8 pad_000[0x120];
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ u8 pad_124[0xC];
} WarpTriggerVars;

typedef char WarpTriggerVarsSizeCheck[(sizeof(WarpTriggerVars) == 0x130) ? 1 : -1];

#endif /* PVARS_WARP_TRIGGER_H */
