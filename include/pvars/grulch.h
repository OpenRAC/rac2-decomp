#ifndef PVARS_GRULCH_H
#define PVARS_GRULCH_H

#include "structs/moby_blocks.h"

/*
 * Class 2952 (MOBY_CLASS_GRULCH).
 * Its update: grulch_update.
 */
typedef struct GrulchVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ u8 pad_110[0x30];
    /* 0x140 */ s32 frames;
    /* 0x144 */ f32 frame;
    /* 0x148 */ u8 pad_148[0x48];
    /* 0x190 */ AimTarget aim;
    /* 0x1B0 */ MoveController move;
    /* 0x2A0 */ u8 pad_2A0[0x90];
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ u8 pad_334[0xC];
    /* 0x340 */ f32 unk_340;
    /* 0x344 */ u8 pad_344[0x8C];
    /* 0x3D0 */ f32 unk_3D0[4];
    /* 0x3E0 */ f32 target_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x8];
    /* 0x3F8 */ f32 unk_3F8;
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ s16 timer_400;
    /* 0x402 */ u8 pad_402[0x2];
    /* 0x404 */ s16 unk_404;
    /* 0x406 */ s16 unk_406;
    /* 0x408 */ Moby *target_408;
    /* 0x40C */ f32 unk_40C;
    /* 0x410 */ u8 pad_410[0x4];
    /* 0x414 */ f32 angle;
    /* 0x418 */ s32 timer_418;
    /* 0x41C */ u8 pad_41C[0x4];
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ f32 unk_424;
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ u8 pad_434[0xC];
    /* 0x440 */ s32 timer_440;
    /* 0x444 */ s32 unk_444;
    /* 0x448 */ s32 unk_448;
    /* 0x44C */ u8 pad_44C[0x4];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ u8 pad_458[0x8];
} GrulchVars;

typedef char GrulchVarsSizeCheck[(sizeof(GrulchVars) == 0x460) ? 1 : -1];

#endif /* PVARS_GRULCH_H */
