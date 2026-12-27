#ifndef PVARS_SMOLG_PATH_LIFT_H
#define PVARS_SMOLG_PATH_LIFT_H

#include "structs/vector.h"
#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

/*
 * Class 2215.
 * Its update: UpdateSmolgPathLift.
 */
typedef struct SmolgPathLiftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 motion[64];
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ f32 vertical_speed;
    /* 0x9C */ u8 pad_9C[0x8];
    /* 0xA4 */ s32 path;
    /* 0xA8 */ u8 pad_A8[0x4];
    /* 0xAC */ s16 at_last;
    /* 0xAE */ u8 pad_AE[0x6];
    /* 0xB4 */ s32 sound;
    /* 0xB8 */ u8 pad_B8[0x10];
    /* 0xC8 */ s32 point;
    /* 0xCC */ s32 needs_trigger;
    /* 0xD0 */ s32 path_ref;
    /* 0xD4 */ s32 has_record;
    /* 0xD8 */ CamOverride *record;
    /* 0xDC */ u8 pad_DC[0x4];
    /* 0xE0 */ Vec4 velocity;
} SmolgPathLiftVars;

typedef char SmolgPathLiftVarsSizeCheck[(sizeof(SmolgPathLiftVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_SMOLG_PATH_LIFT_H */
