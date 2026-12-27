#ifndef PVARS_MUTANT_FIREFLY_H
#define PVARS_MUTANT_FIREFLY_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum MutantFireflyState {
    FIREFLY_STARTS = 0,
    FIREFLY_WAITS = 1,
    FIREFLY_CHANGES_HEIGHT = 2, /* behavior 0: up, 1: down */
    FIREFLY_WAITS_TO_RISE = 3,
    FIREFLY_LEAPS = 4,
    FIREFLY_TAKES_OFF = 5,
    FIREFLY_WANDERS = 6,
    FIREFLY_HUNTS = 7,
    FIREFLY_ATTACKS = 8,
    FIREFLY_IS_HIT = 9,
    FIREFLY_DIES = 11
};

/*
 * Class 2633 (MOBY_CLASS_MUTANT_FIREFLY).
 * Its update: mutant_firefly_update.
 */
typedef struct MutantFireflyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ AimTarget aim;
    /* 0x120 */ u8 pad_120[0x68];
    /* 0x188 */ s16 unk_188;
    /* 0x18A */ u8 pad_18A[0x6];
    /* 0x190 */ void *unk_190;
    /* 0x194 */ u8 pad_194[0x1C];
    /* 0x1B0 */ f32 aim_height;
    /* 0x1B4 */ u8 pad_1B4[0xC];
    /* 0x1C0 */ f32 scale;
    /* 0x1C4 */ u8 pad_1C4[0xC];
    /* 0x1D0 */ f32 ground_point[4];
    /* 0x1E0 */ f32 goal[4];
    /* 0x1F0 */ s32 movement;
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ f32 height_speed;
    /* 0x1FC */ u8 pad_1FC[0x4];
    /* 0x200 */ u8 update_distance;
    /* 0x201 */ u8 full_update_distance;
    /* 0x202 */ s16 glow_slot;
    /* 0x204 */ f32 glow_level;
    /* 0x208 */ s32 attack_kind;
    /* 0x20C */ f32 aim_range;
    /* 0x210 */ s32 shape_index;
    /* 0x214 */ s32 chase_path;
    /* 0x218 */ s32 shape_b;
    /* 0x21C */ s32 shape_c;
    /* 0x220 */ s32 frames_awake;
    /* 0x224 */ f32 lowest_z;
    /* 0x228 */ f32 target_z;
    /* 0x22C */ f32 range;
    /* 0x230 */ s32 wing_delay;
    /* 0x234 */ s32 stuck_frames;
    /* 0x238 */ s32 alert_time;
    /* 0x23C */ s32 call_delay;
    /* 0x240 */ f32 radius;
    /* 0x244 */ f32 turn_speed;
    /* 0x248 */ f32 pitch_velocity;
    /* 0x24C */ f32 bob_height;
    /* 0x250 */ void *group_count;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 timer_258;
    /* 0x25C */ s32 timer_25C;
    /* 0x260 */ f32 sway_speed_x;
    /* 0x264 */ f32 sway_speed_y;
    /* 0x268 */ f32 sway_size;
    /* 0x26C */ f32 sway_phase_x;
    /* 0x270 */ f32 sway_phase_y;
    /* 0x274 */ f32 bob_phase;
    /* 0x278 */ s32 bob_delay;
    /* 0x27C */ f32 min_height;
    /* 0x280 */ s32 first_group;
    /* 0x284 */ s32 second_group;
    /* 0x288 */ f32 ground_offset;
    /* 0x28C */ f32 fall_speed;
    /* 0x290 */ void *spark_effect;
    /* 0x294 */ s32 near_record;
    /* 0x298 */ s32 far_record;
    /* 0x29C */ s32 aim_target;
} MutantFireflyVars;

typedef char MutantFireflyVarsSizeCheck[(sizeof(MutantFireflyVars) == 0x2A0) ? 1 : -1];

#endif /* PVARS_MUTANT_FIREFLY_H */
