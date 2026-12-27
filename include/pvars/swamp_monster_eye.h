#ifndef PVARS_SWAMP_MONSTER_EYE_H
#define PVARS_SWAMP_MONSTER_EYE_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum SwampMonsterEyeBehavior {
    SWAMP_EYE_STARTS = 0,
    SWAMP_EYE_WAITS = 1,
    SWAMP_EYE_GOES_DOWN = 2,
    SWAMP_EYE_COMES_UP = 3,
    SWAMP_EYE_IS_UNDER_WATER = 4,
    SWAMP_EYE_WATCHES = 5,
    SWAMP_EYE_IS_HIT = 6,
    SWAMP_EYE_DIES = 7
};

/*
 * Class 2702 (MOBY_CLASS_SWAMP_MONSTER_I_EYE).
 * Its update: swamp_monster_eye_update.
 */
typedef struct SwampMonsterEyeVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 goal[4];
    /* 0x80 */ f32 target_position[4];
    /* 0x90 */ f32 push[2];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 first_arm;
    /* 0xA4 */ u8 pad_A4[0x4];
    /* 0xA8 */ s32 area_path;
    /* 0xAC */ u32 glow_effect;
    /* 0xB0 */ s32 group;
    /* 0xB4 */ u32 blink_delay;
    /* 0xB8 */ f32 turn_velocity;
    /* 0xBC */ s32 has_goal;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x8];
    /* 0xCC */ s32 linked_index;
    /* 0xD0 */ s32 request_key_D0;
    /* 0xD4 */ s32 request_key_D4;
    /* 0xD8 */ s32 request_D8;
    /* 0xDC */ s32 request_DC;
} SwampMonsterEyeVars;

typedef char SwampMonsterEyeVarsSizeCheck[(sizeof(SwampMonsterEyeVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_EYE_H */
