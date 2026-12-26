#ifndef GLOBALS_CAMERA_OVERRIDE_SLOT_H
#define GLOBALS_CAMERA_OVERRIDE_SLOT_H
#include "common.h"

/* One entry of g_camera_override_slot: cam_alloc_override_slot result. */
typedef struct CameraOverrideSlot {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 f0_c;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ u8 unk_018;
    /* 0x019 */ u8 unk_019;
    /* 0x01A */ u16 h1_a;
    /* 0x01C */ u16 pad1_c;
    /* 0x01E */ u8 b1_e;
    /* 0x01F */ u8 b1_f;
    /* 0x020 */ u8 pad_020[0x10];
    /* 0x030 */ u16 unk_030;
    /* 0x032 */ u16 unk_032;
    /* 0x034 */ s32 unk_034;
} CameraOverrideSlot;

#endif
