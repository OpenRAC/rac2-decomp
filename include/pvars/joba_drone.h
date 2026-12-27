#ifndef PVARS_JOBA_DRONE_H
#define PVARS_JOBA_DRONE_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 3575.
 * Its update: drone_update.
 */
typedef struct JobaDroneVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ s16 flash;
    /* 0x052 */ u8 pad_052[0xE];
    /* 0x060 */ MoveController move;
    /* 0x150 */ AimTarget aim;
    /* 0x170 */ f32 inverse_rot[12];
    /* 0x1A0 */ f32 up[4];
    /* 0x1B0 */ f32 spin[4];
    /* 0x1C0 */ s32 path;
    /* 0x1C4 */ struct Moby *target;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 rise_goal;
    /* 0x1D0 */ f32 sway;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ f32 speed;
    /* 0x1DC */ s32 slot;
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u32 unk_1E4;
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ s16 unk_1EA;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 delay;
    /* 0x1F0 */ s32 color;
    /* 0x1F4 */ s32 color_2;
    /* 0x1F8 */ s32 color_3;
    /* 0x1FC */ s16 mode;
    /* 0x1FE */ s16 is_dying;
} JobaDroneVars;

typedef char JobaDroneVarsSizeCheck[(sizeof(JobaDroneVars) == 0x200) ? 1 : -1];

#endif /* PVARS_JOBA_DRONE_H */
