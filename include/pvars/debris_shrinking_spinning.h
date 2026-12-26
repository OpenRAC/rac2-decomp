#ifndef PVARS_DEBRIS_SHRINKING_SPINNING_H
#define PVARS_DEBRIS_SHRINKING_SPINNING_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Classes 112, 1192 (MOBY_CLASS_EXPLOSION_EFFECT).
 * Its update: debris_update_shrinking_spinning.
 */
typedef struct DebrisShrinkingSpinningVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *parent;
    /* 0x14 */ s32 duration;
    /* 0x18 */ f32 full_size;
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 full_alpha;
} DebrisShrinkingSpinningVars;

#endif /* PVARS_DEBRIS_SHRINKING_SPINNING_H */
