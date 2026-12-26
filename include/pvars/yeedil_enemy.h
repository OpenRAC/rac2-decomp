#ifndef PVARS_YEEDIL_ENEMY_H
#define PVARS_YEEDIL_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 4856.
 * Its update: yeedil_enemy_update.
 */
typedef struct YeedilEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ u8 pad_070[0x10];
    /* 0x080 */ s32 unk_080;
    /* 0x084 */ s32 unk_084;
    /* 0x088 */ u8 pad_088[0x70];
    /* 0x0F8 */ f32 unk_0F8;
    /* 0x0FC */ u8 pad_0FC[0x78];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x18];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 pad_198[0x78];
} YeedilEnemyVars;

typedef char YeedilEnemyVarsSizeCheck[(sizeof(YeedilEnemyVars) == 0x210) ? 1 : -1];

#endif /* PVARS_YEEDIL_ENEMY_H */
