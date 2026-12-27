#ifndef PVARS_GADGETRON_HOUND_H
#define PVARS_GADGETRON_HOUND_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum GadgetronHoundState {
    HOUND_ROAMS = 1,
    HOUND_ROAMS_ALERT = 2,
    HOUND_IS_THROWN = 3,
    HOUND_CIRCLES = 4,
    HOUND_JUMPS_AT_PLAYER = 5,
    HOUND_RIDES = 7,
    HOUND_IS_PULLED_IN = 8
};

/*
 * Class 4022 (MOBY_CLASS_GADGETRON_HOUND_OF_CUDDLY_DEATH).
 * Its update: gadgetron_hound_update.
 */
typedef struct GadgetronHoundVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ WanderState wander;
    /* 0x140 */ TargetMove step;
    /* 0x190 */ u8 pad_190[0x70];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ u8 pad_204[0x1C];
    /* 0x220 */ f32 fall_speed;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ f32 full_scale;
    /* 0x234 */ u8 pad_234[0xC];
    /* 0x240 */ AimTarget aim;
    /* 0x260 */ JointTurn joint1_turn;
    /* 0x2E0 */ f32 hero_position[4];
    /* 0x2F0 */ u8 pad_2F0[0x4];
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 bark_period;
    /* 0x2FC */ s32 bark_delay;
    /* 0x300 */ s16 jump_delay;
    /* 0x302 */ s16 timer_302;
    /* 0x304 */ u8 pad_304[0x2];
    /* 0x306 */ s16 was_hit;
    /* 0x308 */ u8 pad_308[0x4];
    /* 0x30C */ f32 speed_bonus;
    /* 0x310 */ f32 turn_velocity;
    /* 0x314 */ f32 delay;
    /* 0x318 */ s32 look_delay;
    /* 0x31C */ s32 timer_31C;
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 linked_moby;
    /* 0x32C */ s32 linked_moby_2;
    /* 0x330 */ f32 damage;
    /* 0x334 */ u8 pad_334[0xC];
} GadgetronHoundVars;

typedef char GadgetronHoundVarsSizeCheck[(sizeof(GadgetronHoundVars) == 0x340) ? 1 : -1];

#endif /* PVARS_GADGETRON_HOUND_H */
