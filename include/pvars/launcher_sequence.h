#ifndef PVARS_LAUNCHER_SEQUENCE_H
#define PVARS_LAUNCHER_SEQUENCE_H

#include "structs/moby_blocks.h"

/*
 * Class 3396.
 * Its update: launcher_sequence_update.
 */
typedef struct LauncherSequenceVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x44];
    /* 0x094 */ s32 path_index;
    /* 0x098 */ s32 unk_098;
    /* 0x09C */ u8 pad_09C[0x24];
    /* 0x0C0 */ f32 unk_0C0[4];
    /* 0x0D0 */ f32 unk_0D0[4];
    /* 0x0E0 */ f32 unk_0E0[4];
    /* 0x0F0 */ f32 unk_0F0[4];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 angle_104;
    /* 0x108 */ f32 angle_108;
    /* 0x10C */ u8 pad_10C[0x4];
    /* 0x110 */ void *support;
    /* 0x114 */ u8 pad_114[0x4];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 pad_11C[0x14];
} LauncherSequenceVars;

typedef char LauncherSequenceVarsSizeCheck[(sizeof(LauncherSequenceVars) == 0x130) ? 1 : -1];

#endif /* PVARS_LAUNCHER_SEQUENCE_H */
