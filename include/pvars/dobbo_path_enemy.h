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
    /* 0x1F0 */ u8 pad_1F0[0x30];
    /* 0x220 */ AimTarget aim;
    /* 0x240 */ u8 pad_240[0x4];
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ f32 range;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x4];
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ u8 pad_260[0x4];
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ u8 pad_268[0x2];
    /* 0x26A */ s16 unk_26A;
    /* 0x26C */ s16 dobbo_timer;
    /* 0x26E */ u8 pad_26E[0x2];
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x2];
    /* 0x274 */ s16 sound;
    /* 0x276 */ u8 pad_276[0x12];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 length;
    /* 0x294 */ f32 height;
    /* 0x298 */ u8 pad_298[0x8];
} DobboPathEnemyVars;

typedef char DobboPathEnemyVarsSizeCheck[(sizeof(DobboPathEnemyVars) == 0x2A0) ? 1 : -1];

#endif /* PVARS_DOBBO_PATH_ENEMY_H */
