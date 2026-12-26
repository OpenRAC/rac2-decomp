#ifndef PVARS_TRIGGERED_PUSH_H
#define PVARS_TRIGGERED_PUSH_H

#include "common.h"

/*
 * Class 2757.
 * Its update: triggered_push_update.
 */
typedef struct TriggeredPushVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ s32 push_count;
    /* 0x08 */ u8 pad_08[0x8];
} TriggeredPushVars;

typedef char TriggeredPushVarsSizeCheck[(sizeof(TriggeredPushVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGERED_PUSH_H */
