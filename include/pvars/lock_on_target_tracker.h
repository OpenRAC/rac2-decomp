#ifndef PVARS_LOCK_ON_TARGET_TRACKER_H
#define PVARS_LOCK_ON_TARGET_TRACKER_H

#include "common.h"

/*
 * Class 2416.
 * Its update: lock_on_target_tracker_update.
 */
typedef struct LockOnTargetTrackerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0xC];
} LockOnTargetTrackerVars;

typedef char LockOnTargetTrackerVarsSizeCheck[(sizeof(LockOnTargetTrackerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_LOCK_ON_TARGET_TRACKER_H */
