#ifndef PVARS_MAKTAR_NEBULA_LIFT_H
#define PVARS_MAKTAR_NEBULA_LIFT_H

#include "structs/moby_blocks.h"

/*
 * Class 3215.
 * Its update: lift_l02_update.
 */
typedef struct MaktarNebulaLiftVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x40];
    /* 0x060 */ s32 launch_nodes[2];
    /* 0x068 */ s32 cameras[2];
    /* 0x070 */ u8 pad_070[0x8];
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ s32 stops[2];
    /* 0x084 */ s32 sound;
    /* 0x088 */ u8 pad_088[0x8];
    /* 0x090 */ f32 start_position[4];
    /* 0x0A0 */ f32 start_rotation[4];
    /* 0x0B0 */ f32 sway_phase_x;
    /* 0x0B4 */ f32 sway_phase_y;
    /* 0x0B8 */ f32 sway_phase_rot;
    /* 0x0BC */ s32 unk_BC;
    /* 0x0C0 */ u8 pad_0C0[0xC];
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ u8 pad_0D0[0x30];
} MaktarNebulaLiftVars;

typedef char MaktarNebulaLiftVarsSizeCheck[(sizeof(MaktarNebulaLiftVars) == 0x100) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_LIFT_H */
