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
    /* 0x050 */ u8 pad_050[0x4C];
    /* 0x09C */ f32 phase;
    /* 0x0A0 */ u8 pad_0A0[0xC];
    /* 0x0AC */ s32 needs_hero;
    /* 0x0B0 */ u8 pad_0B0[0x1C];
    /* 0x0CC */ s32 cuboid;
    /* 0x0D0 */ u8 pad_0D0[0x30];
} TwoTriggerPlatformVars;

typedef char TwoTriggerPlatformVarsSizeCheck[(sizeof(TwoTriggerPlatformVars) == 0x100) ? 1 : -1];

#endif /* PVARS_TWO_TRIGGER_PLATFORM_H */
