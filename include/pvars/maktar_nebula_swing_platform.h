#ifndef PVARS_MAKTAR_NEBULA_SWING_PLATFORM_H
#define PVARS_MAKTAR_NEBULA_SWING_PLATFORM_H

#include "common.h"

/*
 * Class 2736.
 * Its update: swing_platform_update.
 */
typedef struct MaktarNebulaSwingPlatformVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 saves_bridges;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 move_speed;
    /* 0x10 */ f32 return_fraction;
    /* 0x14 */ f32 beam_angle;
    /* 0x18 */ f32 beam_scroll;
    /* 0x1C */ f32 beam_fade;
    /* 0x20 */ s32 pushed_back_frames;
    /* 0x24 */ s32 value_24;
    /* 0x28 */ f32 *swing_frame;
    /* 0x2C */ s32 sound;
    /* 0x30 */ f32 home[4];
    /* 0x40 */ f32 return_start[4];
    /* 0x50 */ u8 pad_50[0x10];
} MaktarNebulaSwingPlatformVars;

typedef char MaktarNebulaSwingPlatformVarsSizeCheck[(sizeof(MaktarNebulaSwingPlatformVars) == 0x60) ? 1 : -1];

#endif /* PVARS_MAKTAR_NEBULA_SWING_PLATFORM_H */
