#ifndef PVARS_SPACE_TOURIST_H
#define PVARS_SPACE_TOURIST_H

#include "structs/moby_blocks.h"

/*
 * Class 3000 (MOBY_CLASS_SPACE_TOURIST).
 * Its update: space_l12_tourist_update.
 */
typedef struct SpaceTouristVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ u8 pad_110[0x404];
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ u8 pad_518[0x28];
    /* 0x540 */ s32 unk_540;
    /* 0x544 */ s32 group_id;
    /* 0x548 */ s32 unk_548;
    /* 0x54C */ s32 cuboid_index;
    /* 0x550 */ MoveController move;
    /* 0x640 */ u8 pad_640[0x64];
    /* 0x6A4 */ f32 unk_6A4;
    /* 0x6A8 */ u8 pad_6A8[0x7C];
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ u8 pad_728[0x18];
    /* 0x740 */ f32 unk_740[4];
    /* 0x750 */ f32 unk_750[4];
    /* 0x760 */ u8 pad_760[0x10];
    /* 0x770 */ f32 unk_770[4];
    /* 0x780 */ f32 unk_780;
    /* 0x784 */ f32 unk_784;
    /* 0x788 */ f32 unk_788;
    /* 0x78C */ u8 pad_78C[0x4];
    /* 0x790 */ s32 unk_790;
    /* 0x794 */ s32 unk_794;
    /* 0x798 */ s32 unk_798;
    /* 0x79C */ u8 pad_79C[0x8];
    /* 0x7A4 */ f32 target_node;
    /* 0x7A8 */ s32 unk_7A8;
    /* 0x7AC */ f32 speed;
    /* 0x7B0 */ s32 unk_7B0;
    /* 0x7B4 */ f32 unk_7B4;
    /* 0x7B8 */ s32 unk_7B8;
    /* 0x7BC */ s32 unk_7BC;
    /* 0x7C0 */ u8 pad_7C0[0xD0];
} SpaceTouristVars;

typedef char SpaceTouristVarsSizeCheck[(sizeof(SpaceTouristVars) == 0x890) ? 1 : -1];

#endif /* PVARS_SPACE_TOURIST_H */
