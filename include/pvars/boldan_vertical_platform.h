#ifndef PVARS_BOLDAN_VERTICAL_PLATFORM_H
#define PVARS_BOLDAN_VERTICAL_PLATFORM_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

/*
 * Class 4461.
 * Its update: UpdateBoldanVerticalPlatform.
 */
typedef struct BoldanVerticalPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 delay_left;
    /* 0x64 */ s32 speed;
    /* 0x68 */ f32 travel;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ s32 delay;
    /* 0x78 */ s32 uses_left;
    /* 0x7C */ s32 uses;
    /* 0x80 */ f32 lower_position[4];
    /* 0x90 */ f32 upper_position[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ s32 sound_id;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ CamOverride *camera;
    /* 0xBC */ s32 has_camera;
} BoldanVerticalPlatformVars;

typedef char BoldanVerticalPlatformVarsSizeCheck[(sizeof(BoldanVerticalPlatformVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_BOLDAN_VERTICAL_PLATFORM_H */
