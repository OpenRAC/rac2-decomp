#ifndef GLOBALS_CAMERA_MOVE_STATE_H
#define GLOBALS_CAMERA_MOVE_STATE_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_camera_follow_state_l00: CamMove. */
typedef struct CameraMoveState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ VecQuad axis;
    /* 0x040 */ u8 pad_040[0x40];
    /* 0x080 */ VecQuad unk_080;
    /* 0x090 */ u8 pad_090[0x14];
    /* 0x0A4 */ f32 unk_0A4;
    /* 0x0A8 */ u8 pad_0A8[0x4];
    /* 0x0AC */ f32 samples[5];
    /* 0x0C0 */ u8 pad_0C0[0x4];
    /* 0x0C4 */ char *unk_0C4;
    /* 0x0C8 */ u8 pad_0C8[0x19C];
    /* 0x264 */ s32 state;
} CameraMoveState;

#endif
