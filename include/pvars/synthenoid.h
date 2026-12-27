#ifndef PVARS_SYNTHENOID_H
#define PVARS_SYNTHENOID_H

#include "common.h"

struct Moby;

/*
 * The flying helpers of the hero: the Synthenoid (synthenoid_update) and its upgrade, the Kilonoid
 * (kilonoid_update).
 */
typedef struct SynthenoidVars {
    /* 0x00 */ f32 goal[4]; /* its place next to the hero */
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 fade_frames;
    /* 0x24 */ u8 shot_phase; /* 0 or 1, changes with each try to shoot */
    /* 0x25 */ u8 shots;
    /* 0x26 */ u8 stuck_frames;
    /* 0x27 */ s8 sound_slot; /* -1: none */
    /* 0x28 */ struct Moby *target;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 turn_velocity[2];
    /* 0x38 */ s32 slot; /* which of the hero's helpers, -1: none */
    /* 0x3C */ f32 cooldown;
    /* 0x40 */ s32 max_shots;
    /* 0x44 */ u8 pad_44[0x2];
    /* 0x46 */ s16 is_hidden; /* during a cutscene */
    /* 0x48 */ f32 wobble_angle_a;
    /* 0x4C */ f32 wobble_angle_b;
    /* 0x50 */ f32 bob_height; /* along its up axis */
    /* 0x54 */ f32 bob_angle;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ f32 hero_position[4]; /* one frame ago */
    /* 0x70 */ u8 pad_70[0x341];
    /* 0x3B1 */ u8 unk_3B1;
} SynthenoidVars;

#endif /* PVARS_SYNTHENOID_H */
