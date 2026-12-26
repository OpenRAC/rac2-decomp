#ifndef PVARS_YEEDIL_TURRET_H
#define PVARS_YEEDIL_TURRET_H

#include "structs/moby_blocks.h"

/*
 * Class 4847.
 * Its update: UpdateTargetedProjectileBursts.
 */
typedef struct YeedilTurretVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x1C];
    /* 0x180 */ f32 unk_180[4];
    /* 0x190 */ f32 unk_190[4];
    /* 0x1A0 */ f32 phase;
    /* 0x1A4 */ u8 pad_1A4[0x4];
    /* 0x1A8 */ f32 yaw;
    /* 0x1AC */ f32 pitch;
    /* 0x1B0 */ void *selected;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ s32 voice_index;
    /* 0x1BC */ u8 pad_1BC[0x14];
} YeedilTurretVars;

typedef char YeedilTurretVarsSizeCheck[(sizeof(YeedilTurretVars) == 0x1D0) ? 1 : -1];

#endif /* PVARS_YEEDIL_TURRET_H */
