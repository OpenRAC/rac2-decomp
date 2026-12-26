#ifndef PVARS_OOZLA_PATH_FERRY_H
#define PVARS_OOZLA_PATH_FERRY_H

#include "structs/moby_blocks.h"

/*
 * Class 2556.
 * Its update: path_ferry_update.
 */
typedef struct OozlaPathFerryVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x3C];
    /* 0x08C */ s32 unk_08C;
    /* 0x090 */ u8 pad_090[0x60];
    /* 0x0F0 */ f32 yaw;
    /* 0x0F4 */ f32 rate_F4;
    /* 0x0F8 */ f32 unk_0F8;
    /* 0x0FC */ u8 pad_0FC[0x78];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x7C];
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 pad_1F8[0x98];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0x8];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ Moby *child;
    /* 0x2B0 */ f32 lookahead;
    /* 0x2B4 */ f32 rate_2B4;
    /* 0x2B8 */ f32 rate_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ f32 max_length;
    /* 0x2C8 */ u8 pad_2C8[0x4];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x14];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 pad_2F4[0x8C];
} OozlaPathFerryVars;

typedef char OozlaPathFerryVarsSizeCheck[(sizeof(OozlaPathFerryVars) == 0x380) ? 1 : -1];

#endif /* PVARS_OOZLA_PATH_FERRY_H */
