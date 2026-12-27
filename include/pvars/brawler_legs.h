#ifndef PVARS_BRAWLER_LEGS_H
#define PVARS_BRAWLER_LEGS_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 2628 (MOBY_CLASS_B2_BRAWLER_LEGS).
 * Its update: brawler_legs_update.
 */
typedef struct BrawlerLegsVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ s16 flash;
    /* 0x142 */ u8 pad_142[0xE];
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ Manipulator part_170;
    /* 0x1B0 */ Manipulator part_1B0;
    /* 0x1F0 */ Manipulator part_1F0;
    /* 0x230 */ f32 target_position[4];
    /* 0x240 */ s32 body_part;
    /* 0x244 */ s32 body;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ f32 turn_limit;
    /* 0x250 */ s32 glow_color;
    /* 0x254 */ s32 glow_color_2;
    /* 0x258 */ s32 glow_color_3;
    /* 0x25C */ u8 pad_25C[0x4];
    /* 0x260 */ Moby *top;
    /* 0x264 */ struct Moby *hit_source;
    /* 0x268 */ s32 aim_target;
    /* 0x26C */ s32 slot;
    /* 0x270 */ s32 color;
    /* 0x274 */ s32 color_2;
    /* 0x278 */ s32 color_3;
    /* 0x27C */ u8 pad_27C[0x2];
    /* 0x27E */ s16 is_started;
    /* 0x280 */ s16 is_hurt;
    /* 0x282 */ s16 phase;
    /* 0x284 */ s16 sees_target;
    /* 0x286 */ s16 delay;
    /* 0x288 */ s16 unk_288;
    /* 0x28A */ s16 previous_state;
    /* 0x28C */ s16 saved_anim;
    /* 0x28E */ s16 previous_behavior;
    /* 0x290 */ s16 forced;
    /* 0x292 */ s16 unk_292;
    /* 0x294 */ u8 pad_294[0x8C];
} BrawlerLegsVars;

typedef char BrawlerLegsVarsSizeCheck[(sizeof(BrawlerLegsVars) == 0x320) ? 1 : -1];

#endif /* PVARS_BRAWLER_LEGS_H */
