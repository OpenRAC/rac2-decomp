#ifndef PVARS_CRAWLER_H
#define PVARS_CRAWLER_H

#include "structs/moby_blocks.h"

/*
 * Class 2502 (MOBY_CLASS_SPITTING_DUNE_CRAWLER).
 * Its update: UpdateTaboraChaseEnemyAI.
 */
typedef struct CrawlerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ BreakableParts parts;
    /* 0x114 */ u8 pad_114[0xC];
    /* 0x120 */ MoveController move;
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ u8 pad_220[0x10];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x8];
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ u8 pad_24C[0x4];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x188];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ f32 point[4];
    /* 0x400 */ s32 moby_index_400;
    /* 0x404 */ s32 handle;
    /* 0x408 */ s16 unk_408;
    /* 0x40A */ u8 pad_40A[0x2];
    /* 0x40C */ u8 unk_40C;
    /* 0x40D */ u8 unk_40D;
    /* 0x40E */ s16 unk_40E;
    /* 0x410 */ s32 face_box_index_410;
    /* 0x414 */ s32 unk_414;
    /* 0x418 */ s32 edge_box_index_418;
    /* 0x41C */ s32 face_box_index_41C;
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ s32 edge_box_index_424;
    /* 0x428 */ s32 shape_index;
    /* 0x42C */ u8 pad_42C[0x4];
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ u8 pad_438[0x8];
    /* 0x440 */ s32 unk_440;
    /* 0x444 */ u8 pad_444[0x4];
    /* 0x448 */ s32 unk_448;
    /* 0x44C */ s32 unk_44C;
    /* 0x450 */ u8 pad_450[0x18];
    /* 0x468 */ s32 moby_index_468;
    /* 0x46C */ f32 unk_46C;
    /* 0x470 */ f32 unk_470;
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ u8 pad_478[0x8];
    /* 0x480 */ s32 unk_480;
    /* 0x484 */ u8 pad_484[0x8];
    /* 0x48C */ s32 unk_48C;
} CrawlerVars;

typedef char CrawlerVarsSizeCheck[(sizeof(CrawlerVars) == 0x490) ? 1 : -1];

#endif /* PVARS_CRAWLER_H */
