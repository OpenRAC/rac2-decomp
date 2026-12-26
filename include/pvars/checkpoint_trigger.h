#ifndef PVARS_CHECKPOINT_TRIGGER_H
#define PVARS_CHECKPOINT_TRIGGER_H

#include "common.h"

/*
 * Class 805 (MOBY_CLASS_SPAWN_POINT).
 * Its update: checkpoint_trigger_update.
 */
typedef struct CheckpointTriggerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 current_flags;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
} CheckpointTriggerVars;

typedef char CheckpointTriggerVarsSizeCheck[(sizeof(CheckpointTriggerVars) == 0x30) ? 1 : -1];

#endif /* PVARS_CHECKPOINT_TRIGGER_H */
