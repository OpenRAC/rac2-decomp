#ifndef PVARS_MUCKDWELLER_H
#define PVARS_MUCKDWELLER_H

#include "structs/moby_blocks.h"

/*
 * Class 2859 (MOBY_CLASS_MUTANT_MUCKDWELLER).
 * Its update: muckdweller_update.
 */
typedef struct MuckdwellerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x70];
    /* 0x0C0 */ void *unk_0C0;
    /* 0x0C4 */ u8 pad_0C4[0x1C];
    /* 0x0E0 */ f32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0xC];
    /* 0x0F0 */ f32 unk_0F0;
    /* 0x0F4 */ u8 pad_0F4[0x1C];
    /* 0x110 */ HitReaction reaction;
    /* 0x1C0 */ MoveController move;
    /* 0x2B0 */ f32 target_2B0[4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 pad_2C4[0x8];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ u8 pad_2D4[0xC];
    /* 0x2E0 */ AimTarget aim;
    /* 0x300 */ u8 pad_300[0x80];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 pad_38C[0x4];
    /* 0x390 */ f32 target_390[4];
    /* 0x3A0 */ f32 unk_3A0[4];
    /* 0x3B0 */ u8 pad_3B0[0xC];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 pad_3C4[0xC];
    /* 0x3D0 */ u8 unk_3D0;
    /* 0x3D1 */ u8 unk_3D1;
    /* 0x3D2 */ u8 unk_3D2;
    /* 0x3D3 */ u8 unk_3D3;
    /* 0x3D4 */ u8 pad_3D4[0x2];
    /* 0x3D6 */ s16 timer_3D6;
    /* 0x3D8 */ s16 timer_3D8;
    /* 0x3DA */ s16 unk_3DA;
    /* 0x3DC */ f32 unk_3DC;
    /* 0x3E0 */ u8 pad_3E0[0x4];
    /* 0x3E4 */ u8 unk_3E4;
    /* 0x3E5 */ u8 pad_3E5[0xB];
    /* 0x3F0 */ void *particle;
    /* 0x3F4 */ f32 distance;
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ void *unk_3FC;
    /* 0x400 */ void *unk_400;
    /* 0x404 */ s32 timer_404;
    /* 0x408 */ s32 unk_408;
    /* 0x40C */ s32 unk_40C;
    /* 0x410 */ s32 unk_410;
    /* 0x414 */ s32 unk_414;
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ s32 unk_41C;
} MuckdwellerVars;

typedef char MuckdwellerVarsSizeCheck[(sizeof(MuckdwellerVars) == 0x420) ? 1 : -1];

#endif /* PVARS_MUCKDWELLER_H */
