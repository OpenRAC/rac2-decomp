#ifndef STRUCTS_CAMERA_CAM_MOBY_INIT_TRACKING_H
#define STRUCTS_CAMERA_CAM_MOBY_INIT_TRACKING_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CamMobyVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 aim_point[4];
    /* 0x20 */ f32 target_offset[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 frames;
    /* 0x36 */ s16 joint;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} CamMobyVars;

#endif
