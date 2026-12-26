#ifndef PVARS_DOBBO_PATH_ENEMY_H
#define PVARS_DOBBO_PATH_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 3415.
 * Its update: dobbo_path_enemy_update.
 */
typedef struct DobboPathEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ WanderState wander;
    /* 0x220 */ AimTarget aim;
    /* 0x240 */ u8 pad_240[0x4];
    /* 0x244 */ s32 next_path;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ f32 range;
    /* 0x250 */ s32 path;
    /* 0x254 */ s32 area;
    /* 0x258 */ u8 pad_258[0x4];
    /* 0x25C */ f32 travel_time;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ f32 height_limit;
    /* 0x268 */ u8 pad_268[0x2];
    /* 0x26A */ s16 is_flying;
    /* 0x26C */ s16 dobbo_timer;
    /* 0x26E */ s16 timer_26E;
    /* 0x270 */ s16 was_hit;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 sound;
    /* 0x276 */ u8 pad_276[0x2];
    /* 0x278 */ f32 bob_phase;
    /* 0x27C */ f32 bob_offset;
    /* 0x280 */ f32 wobble_phase;
    /* 0x284 */ f32 wobble_turn;
    /* 0x288 */ f32 start_z;
    /* 0x28C */ s32 aim_target;
    /* 0x290 */ f32 length;
    /* 0x294 */ f32 height;
    /* 0x298 */ u8 pad_298[0x8];
} DobboPathEnemyVars;

typedef char DobboPathEnemyVarsSizeCheck[(sizeof(DobboPathEnemyVars) == 0x2A0) ? 1 : -1];

#endif /* PVARS_DOBBO_PATH_ENEMY_H */
