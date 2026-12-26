#ifndef PVARS_HRUGIS_CLOUD_BOSS_H
#define PVARS_HRUGIS_CLOUD_BOSS_H

#include "structs/moby_blocks.h"

/*
 * Class 3973.
 * Its update: hrugis_boss_update.
 */
typedef struct HrugisCloudBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ f32 unk_260[4];
    /* 0x270 */ f32 unk_270[4];
    /* 0x280 */ f32 previous[4];
    /* 0x290 */ f32 point[4];
    /* 0x2A0 */ u8 pad_2A0[0x10];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ void *list_2C0;
    /* 0x2C4 */ void *list_2C4;
    /* 0x2C8 */ void *childpos;
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ s32 timer;
    /* 0x2E0 */ f32 unk_2E0;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 pad_2E8[0x9];
    /* 0x2F1 */ u8 unk_2F1;
    /* 0x2F2 */ u8 pad_2F2[0x3F];
    /* 0x331 */ u8 unk_331;
    /* 0x332 */ u8 pad_332[0x3F];
    /* 0x371 */ u8 unk_371;
    /* 0x372 */ u8 pad_372[0x3F];
    /* 0x3B1 */ u8 unk_3B1;
    /* 0x3B2 */ u8 pad_3B2[0x3E];
} HrugisCloudBossVars;

typedef char HrugisCloudBossVarsSizeCheck[(sizeof(HrugisCloudBossVars) == 0x3F0) ? 1 : -1];

#endif /* PVARS_HRUGIS_CLOUD_BOSS_H */
