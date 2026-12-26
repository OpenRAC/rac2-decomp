#ifndef PVARS_GROUP_STEERING_H
#define PVARS_GROUP_STEERING_H

#include "common.h"

/*
 * Class 2833.
 * Its update: group_steering_update.
 */
typedef struct GroupSteeringVars {
    /* 0x00 */ s32 voice_slot;
    /* 0x04 */ u8 pad_04[0xC];
} GroupSteeringVars;

typedef char GroupSteeringVarsSizeCheck[(sizeof(GroupSteeringVars) == 0x10) ? 1 : -1];

#endif /* PVARS_GROUP_STEERING_H */
