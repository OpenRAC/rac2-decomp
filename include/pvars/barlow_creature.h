#ifndef PVARS_BARLOW_CREATURE_H
#define PVARS_BARLOW_CREATURE_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 2234.
 * Its update: barlow_creature_update.
 */
typedef struct BarlowCreatureVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ f32 home[4];
    /* 0x120 */ f32 body_scale;
    /* 0x124 */ f32 speed;
    /* 0x128 */ u8 pad_128[0x4];
    /* 0x12C */ f32 effect_size;
    /* 0x130 */ f32 effect_frames;
    /* 0x134 */ u8 pad_134[0xC];
    /* 0x140 */ MoveController move;
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ s32 near_target;
    /* 0x254 */ s32 far_target;
    /* 0x258 */ s32 sees_near;
    /* 0x25C */ s32 sees_far;
    /* 0x260 */ f32 end_size[4];
    /* 0x270 */ f32 beam_end[4];
    /* 0x280 */ f32 aim_direction[4];
    /* 0x290 */ u8 pad_290[0x8];
    /* 0x298 */ f32 near_distance;
    /* 0x29C */ f32 far_distance;
    /* 0x2A0 */ s16 attack_delay;
    /* 0x2A2 */ s16 timer_2A2;
    /* 0x2A4 */ u8 pad_2A4[0x2];
    /* 0x2A6 */ s16 was_hit;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ struct Moby *target_moby;
    /* 0x2B0 */ s32 idle_count;
    /* 0x2B4 */ f32 turn_velocity;
    /* 0x2B8 */ f32 anim;
    /* 0x2BC */ s32 timer_2BC;
    /* 0x2C0 */ f32 target_effect_size;
    /* 0x2C4 */ s32 path;
    /* 0x2C8 */ f32 beam_length;
    /* 0x2CC */ s32 previous_path;
    /* 0x2D0 */ s32 frames;
    /* 0x2D4 */ s32 home_cuboid;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 attack_area;
    /* 0x2E0 */ s32 light_slot;
    /* 0x2E4 */ f32 bite_damage;
    /* 0x2E8 */ f32 beam_damage;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ s32 home_slot;
    /* 0x2F4 */ u8 pad_2F4[0xC];
    /* 0x300 */ s16 timer_300;
    /* 0x302 */ u8 pad_302[0x4];
    /* 0x306 */ u8 current;
    /* 0x307 */ u8 unk_307;
    /* 0x308 */ s32 is_beam_on;
    /* 0x30C */ s32 unk_30C;
} BarlowCreatureVars;

typedef char BarlowCreatureVarsSizeCheck[(sizeof(BarlowCreatureVars) == 0x310) ? 1 : -1];

#endif /* PVARS_BARLOW_CREATURE_H */
