#ifndef PVARS_RANGED_ENEMY_H
#define PVARS_RANGED_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 2501.
 * Its update: ranged_l02_enemy_update, ranged_l15_enemy_update.
 */
typedef struct RangedEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x68];
    /* 0x278 */ f32 yaw;
    /* 0x27C */ u8 pad_27C[0x78];
    /* 0x2F4 */ f32 pitch;
    /* 0x2F8 */ u8 pad_2F8[0x20];
    /* 0x318 */ s32 path;
    /* 0x31C */ u8 pad_31C[0x4];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 cuboid_index_324;
    /* 0x328 */ s32 group;
    /* 0x32C */ s32 cuboid_index_32C;
    /* 0x330 */ u8 pad_330[0x4];
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ f32 target[4];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ u8 pad_358[0x8];
    /* 0x360 */ f32 unk_360[4];
    /* 0x370 */ void *unk_370;
    /* 0x374 */ s16 unk_374;
    /* 0x376 */ u8 pad_376[0x2];
    /* 0x378 */ s16 timer_378;
    /* 0x37A */ u8 pad_37A[0x2];
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s16 timer_380;
    /* 0x382 */ s16 unk_382;
    /* 0x384 */ s16 unk_384;
    /* 0x386 */ s16 timer_386;
    /* 0x388 */ f32 phase;
    /* 0x38C */ f32 unk_38C;
} RangedEnemyVars;

typedef char RangedEnemyVarsSizeCheck[(sizeof(RangedEnemyVars) == 0x390) ? 1 : -1];

#endif /* PVARS_RANGED_ENEMY_H */
