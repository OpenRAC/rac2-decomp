#ifndef GLOBALS_CAM_OVERRIDE_SLOTS_H
#define GLOBALS_CAM_OVERRIDE_SLOTS_H
#include "common.h"

/* One entry of g_cam_l16_override_slots: slot pool records. */
typedef struct CamOverrideSlots {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ u8 unk_018;
    /* 0x019 */ u8 unk_019;
    /* 0x01A */ s16 unk_01A;
    /* 0x01C */ u8 unk_01C;
    /* 0x01D */ u8 unk_01D;
    /* 0x01E */ u8 unk_01E;
    /* 0x01F */ u8 unk_01F;
    /* 0x020 */ u8 pad_020[0x10];
    /* 0x030 */ s16 unk_030;
    /* 0x032 */ s16 unk_032;
    /* 0x034 */ s32 unk_034;
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ s32 unk_03C;
} CamOverrideSlots;

#endif
