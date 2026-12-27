#ifndef PVARS_LANCER_H
#define PVARS_LANCER_H

#include "common.h"

struct Moby;

/*
 * Class 1490 (MOBY_CLASS_LANCER).
 * Its update: lancer_update.
 */
typedef struct LancerVars {
    /* 0x00 */ struct Moby *locked;
    /* 0x04 */ s16 target_class;
    /* 0x06 */ s16 empty_delay;
    /* 0x08 */ s32 recoil;
    /* 0x0C */ f32 cooldown_left;
    /* 0x10 */ s16 is_lit;
    /* 0x12 */ s16 owner_index;
    /* 0x14 */ f32 values_14[4];
    /* 0x24 */ s32 light;
    /* 0x28 */ s32 fire_frames;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ struct Moby *last_target;
    /* 0x34 */ s32 spark_delay;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s32 rumble;
} LancerVars;

#endif /* PVARS_LANCER_H */
