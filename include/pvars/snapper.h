#ifndef PVARS_SNAPPER_H
#define PVARS_SNAPPER_H

#include "structs/moby_blocks.h"

/*
 * Class 3019 (MOBY_CLASS_TWO_HEADED_SMOLGIAN_SNAPPER).
 * Its update: snapper_update.
 */
typedef struct SnapperVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ u8 pad_200[0x40];
    /* 0x240 */ AimTarget aim;
    /* 0x260 */ BreakableParts parts;
    /* 0x274 */ u8 pad_274[0x410];
    /* 0x684 */ s32 path;
    /* 0x688 */ u8 pad_688[0x14];
    /* 0x69C */ s16 unk_69C;
    /* 0x69E */ s16 unk_69E;
    /* 0x6A0 */ u8 pad_6A0[0x18];
    /* 0x6B8 */ s32 platform_index;
    /* 0x6BC */ u8 pad_6BC[0x4];
    /* 0x6C0 */ f32 unk_6C0[4];
    /* 0x6D0 */ u8 pad_6D0[0xC];
    /* 0x6DC */ s32 leader_index;
    /* 0x6E0 */ u8 pad_6E0[0x20];
    /* 0x700 */ f32 unk_700;
    /* 0x704 */ s32 unk_704;
    /* 0x708 */ s32 unk_708;
    /* 0x70C */ u8 pad_70C[0x4];
    /* 0x710 */ f32 unk_710[4];
    /* 0x720 */ void *unk_720;
    /* 0x724 */ u8 pad_724[0xC];
    /* 0x730 */ s32 unk_730;
    /* 0x734 */ u8 pad_734[0x4];
    /* 0x738 */ s32 unk_738;
    /* 0x73C */ u8 pad_73C[0xC];
    /* 0x748 */ void *unk_748;
    /* 0x74C */ void *nearest;
    /* 0x750 */ s32 unk_750;
    /* 0x754 */ u8 pad_754[0x19C];
} SnapperVars;

typedef char SnapperVarsSizeCheck[(sizeof(SnapperVars) == 0x8F0) ? 1 : -1];

#endif /* PVARS_SNAPPER_H */
