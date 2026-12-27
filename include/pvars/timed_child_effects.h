#ifndef PVARS_TIMED_CHILD_EFFECTS_H
#define PVARS_TIMED_CHILD_EFFECTS_H

#include "common.h"

struct Moby;

/*
 * Class 2491.
 * Its update: UpdateTimedChildEffects.
 */
typedef struct TimedChildEffectsVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 blend;
    /* 0x10 */ struct Moby *child_moby;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ s32 saved_flags;
    /* 0x24 */ u8 pad_24[0xC];
    /* 0x30 */ s32 handle;
} TimedChildEffectsVars;

#endif /* PVARS_TIMED_CHILD_EFFECTS_H */
