#ifndef PVARS_BOLT_EFFECT_H
#define PVARS_BOLT_EFFECT_H

#include "common.h"

/*
 * Its update: bolt_effect_update.
 */
typedef struct BoltEffectVars {
    /* 0x00 */ f32 velocity[4]; /* 0x00 */
    /* 0x10 */ f32 unk_10; /* 0x10 */
    /* 0x14 */ s32 unk_14; /* 0x14 */
    /* 0x18 */ s32 owner; /* 0x18 */
    /* 0x1C */ s16 frames_left;
    /* 0x1E */ s16 lifetime_frames; /* 0x1C */
    /* 0x20 */ f32 hero_distance; /* 0x20 */
    /* 0x24 */ s32 was_approaching;
    /* 0x28 */ s32 flyby_sound_played; /* 0x24 */
} BoltEffectVars;

#endif /* PVARS_BOLT_EFFECT_H */
