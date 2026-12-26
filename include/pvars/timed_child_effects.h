#ifndef PVARS_TIMED_CHILD_EFFECTS_H
#define PVARS_TIMED_CHILD_EFFECTS_H

#include "common.h"

/*
 * Class 2491.
 * Its update: UpdateTimedChildEffects.
 */
typedef struct TimedChildEffectsVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ s32 unk_30;
} TimedChildEffectsVars;

#endif /* PVARS_TIMED_CHILD_EFFECTS_H */
