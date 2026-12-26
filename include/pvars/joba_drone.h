#ifndef PVARS_JOBA_DRONE_H
#define PVARS_JOBA_DRONE_H

#include "structs/moby_blocks.h"

/*
 * Class 3575.
 * Its update: drone_update.
 */
typedef struct JobaDroneVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ s16 unk_050;
    /* 0x052 */ u8 pad_052[0xE];
    /* 0x060 */ MoveController move;
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ u8 pad_170[0x40];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ void *unk_1C4;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ u8 pad_1CC[0x4];
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ s32 slot;
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u32 unk_1E4;
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ s16 unk_1EA;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 delay;
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ s32 unk_1F8;
    /* 0x1FC */ s16 mode;
    /* 0x1FE */ s16 unk_1FE;
} JobaDroneVars;

typedef char JobaDroneVarsSizeCheck[(sizeof(JobaDroneVars) == 0x200) ? 1 : -1];

#endif /* PVARS_JOBA_DRONE_H */
