#ifndef PVARS_MOTHERSHIP_H
#define PVARS_MOTHERSHIP_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 3967 (MOBY_CLASS_MOTHERSHIP_BOSS_PART).
 * Its update: mothership_boss_part_update.
 */
typedef struct MothershipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ BreakableParts parts;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ s32 path_ids[8];
    /* 0x250 */ u8 pad_250[0xA0];
    /* 0x2F0 */ s16 hud_time_step;
    /* 0x2F2 */ s16 health_step;
    /* 0x2F4 */ s16 hud_time_max;
    /* 0x2F6 */ s16 part_health_step;
    /* 0x2F8 */ s16 stat_step;
    /* 0x2FA */ s16 boss_hud_stat;
    /* 0x2FC */ s16 second_stat_step;
    /* 0x2FE */ s16 second_stat_max;
    /* 0x300 */ f32 damage;
    /* 0x304 */ f32 shot_damage;
    /* 0x308 */ u8 pad_308[0x1C];
    /* 0x324 */ f32 core_health;
    /* 0x328 */ u8 pad_328[0x4];
    /* 0x32C */ f32 part_health;
    /* 0x330 */ u8 pad_330[0x4];
    /* 0x334 */ s16 blink_level_334;
    /* 0x336 */ s16 blink_level_336;
    /* 0x338 */ u8 pad_338[0x2];
    /* 0x33A */ s16 aim_speed;
    /* 0x33C */ s16 push_speed;
    /* 0x33E */ u8 pad_33E[0xA];
    /* 0x348 */ s32 timer_348;
    /* 0x34C */ s16 timer_34C;
    /* 0x34E */ u8 pad_34E[0xA];
    /* 0x358 */ struct Moby *links[5];
    /* 0x36C */ struct Moby *children[5];
    /* 0x380 */ f32 wander_angle;
    /* 0x384 */ u8 pad_384[0xC];
    /* 0x390 */ s16 mode;
    /* 0x392 */ s16 path_step;
    /* 0x394 */ s16 path_slot;
    /* 0x396 */ s16 path_point;
    /* 0x398 */ u8 pad_398[0x6];
    /* 0x39E */ s16 ring_position;
    /* 0x3A0 */ f32 path_goal[4];
    /* 0x3B0 */ u8 pad_3B0[0x20];
    /* 0x3D0 */ f32 target_position[4];
    /* 0x3E0 */ f32 aim_start[4];
    /* 0x3F0 */ f32 aim_end[4];
    /* 0x400 */ void *clear_target;
    /* 0x404 */ u8 path_is_clear;
    /* 0x405 */ u8 target_is_visible;
    /* 0x406 */ s16 unk_406;
    /* 0x408 */ u8 pad_408[0x4];
    /* 0x40C */ struct Moby *effect;
    /* 0x410 */ f32 up[4];
    /* 0x420 */ u8 pad_420[0x10];
    /* 0x430 */ Manipulator joint22_part;
    /* 0x470 */ Manipulator joint26_part;
    /* 0x4B0 */ Manipulator joint27_part;
    /* 0x4F0 */ u8 pad_4F0[0x1];
    /* 0x4F1 */ u8 unk_4F1;
    /* 0x4F2 */ u8 pad_4F2[0x3F];
    /* 0x531 */ u8 unk_531;
    /* 0x532 */ u8 pad_532[0x3E];
    /* 0x570 */ f32 gun_turn;
    /* 0x574 */ u8 pad_574[0x4];
    /* 0x578 */ f32 body_turn;
    /* 0x57C */ f32 speed;
    /* 0x580 */ f32 unk_580;
    /* 0x584 */ f32 unk_584;
    /* 0x588 */ f32 height_offset;
    /* 0x58C */ s32 height_speed;
    /* 0x590 */ s32 unk_590;
    /* 0x594 */ s32 joint_index;
    /* 0x598 */ s32 timer_598;
    /* 0x59C */ struct Moby *held_object;
    /* 0x5A0 */ u8 pad_5A0[0x8];
    /* 0x5A8 */ s32 is_stunned;
    /* 0x5AC */ s32 shots_fired;
    /* 0x5B0 */ s32 has_started;
    /* 0x5B4 */ u8 pad_5B4[0x4];
    /* 0x5B8 */ f32 target_distance;
    /* 0x5BC */ f32 arena_distance;
    /* 0x5C0 */ f32 target_height;
    /* 0x5C4 */ s32 timer_5C4;
    /* 0x5C8 */ f32 speed_now;
    /* 0x5CC */ s32 speed_change;
    /* 0x5D0 */ f32 speed_goal;
    /* 0x5D4 */ f32 height_goal;
    /* 0x5D8 */ s32 is_rising;
    /* 0x5DC */ s32 unk_5DC;
    /* 0x5E0 */ u8 pad_5E0[0x10];
    /* 0x5F0 */ s32 attack_kind;
    /* 0x5F4 */ u8 pad_5F4[0x10];
    /* 0x604 */ s32 was_active;
    /* 0x608 */ s32 part_cooldown;
    /* 0x60C */ s32 hatch_index;
    /* 0x610 */ struct Moby *held;
    /* 0x614 */ struct Moby *held_child;
    /* 0x618 */ u8 pad_618[0x8];
    /* 0x620 */ void *unk_620;
    /* 0x624 */ void *unk_624;
    /* 0x628 */ u8 pad_628[0x8];
} MothershipVars;

typedef char MothershipVarsSizeCheck[(sizeof(MothershipVars) == 0x630) ? 1 : -1];

#endif /* PVARS_MOTHERSHIP_H */
