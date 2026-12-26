#ifndef PVARS_GORN_SHIP_H
#define PVARS_GORN_SHIP_H

#include "structs/moby_blocks.h"

/*
 * Class 4625.
 * Its update: gorn_ship_update.
 */
typedef struct GornShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0xE];
    /* 0x02E */ s16 unk_02E;
    /* 0x030 */ u8 pad_030[0x150];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 linked_moby;
    /* 0x264 */ s32 is_leaving;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 parts_left;
    /* 0x270 */ s32 parts_ready;
    /* 0x274 */ s32 timer_274;
    /* 0x278 */ s32 has_crashed;
    /* 0x27C */ f32 fall_speed;
    /* 0x280 */ f32 joint14_matrix[16];
    /* 0x2C0 */ f32 joint16_matrix[16];
    /* 0x300 */ f32 joint18_matrix[16];
    /* 0x340 */ f32 joint15_matrix[16];
    /* 0x380 */ f32 joint17_matrix[16];
    /* 0x3C0 */ f32 joint19_matrix[16];
    /* 0x400 */ f32 angles[4];
    /* 0x410 */ f32 velocity[4];
    /* 0x420 */ u8 pad_420[0x10];
    /* 0x430 */ f32 last_position[4];
    /* 0x440 */ s32 gun_side;
    /* 0x444 */ s32 timer_444;
    /* 0x448 */ s32 path;
    /* 0x44C */ s32 route_index;
    /* 0x450 */ s32 fire_delay;
    /* 0x454 */ s32 shot_index;
    /* 0x458 */ s32 sound;
    /* 0x45C */ s32 is_silent;
    /* 0x460 */ Manipulator joint12_part;
    /* 0x4A0 */ Manipulator joint13_part;
    /* 0x4E0 */ Manipulator joint14_part;
    /* 0x520 */ Manipulator joint15_part;
    /* 0x560 */ Manipulator joint16_part;
    /* 0x5A0 */ Manipulator joint17_part;
    /* 0x5E0 */ Manipulator joint18_part;
    /* 0x620 */ Manipulator joint19_part;
} GornShipVars;

typedef char GornShipVarsSizeCheck[(sizeof(GornShipVars) == 0x660) ? 1 : -1];

#endif /* PVARS_GORN_SHIP_H */
