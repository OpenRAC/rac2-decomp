#ifndef PVARS_CHARGED_SHOT_H
#define PVARS_CHARGED_SHOT_H

struct Moby;

#include "common.h"

/*
 * Class 1523.
 * Its update: UpdateChargedBlast, charged_shot_update.
 */
typedef struct ChargedShotVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 is_other_slot;
    /* 0x14 */ s32 frames;
    /* 0x18 */ u8 pad_18[0x14];
    /* 0x2C */ s16 light;
    /* 0x2E */ s16 on_planet;
    /* 0x30 */ f32 up[4];
    /* 0x40 */ s16 in_flight;
    /* 0x42 */ s16 can_hit_owner;
    /* 0x44 */ struct Moby *owner;
    /* 0x48 */ f32 turn_velocity[2];
    /* 0x50 */ f32 direction[4];
} ChargedShotVars;

#endif /* PVARS_CHARGED_SHOT_H */
