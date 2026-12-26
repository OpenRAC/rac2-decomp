#ifndef PVARS_TWO_TRIGGER_PLATFORM_H
#define PVARS_TWO_TRIGGER_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 2357.
 * Its update: UpdateTwoTriggerPathPlatform.
 */
typedef struct TwoTriggerPlatformVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x40];
    /* 0x090 */ s32 target;
    /* 0x094 */ u8 pad_094[0x8];
    /* 0x09C */ f32 phase;
    /* 0x0A0 */ s32 trigger1;
    /* 0x0A4 */ s32 path1;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 needs_hero;
    /* 0x0B0 */ s32 trigger2;
    /* 0x0B4 */ s32 path2;
    /* 0x0B8 */ s32 unk_B8;
    /* 0x0BC */ s32 unk_BC;
    /* 0x0C0 */ s32 gate;
    /* 0x0C4 */ f32 unk_C4;
    /* 0x0C8 */ f32 wait;
    /* 0x0CC */ s32 cuboid;
    /* 0x0D0 */ u8 pad_0D0[0x30];
} TwoTriggerPlatformVars;

typedef char TwoTriggerPlatformVarsSizeCheck[(sizeof(TwoTriggerPlatformVars) == 0x100) ? 1 : -1];

#endif /* PVARS_TWO_TRIGGER_PLATFORM_H */
