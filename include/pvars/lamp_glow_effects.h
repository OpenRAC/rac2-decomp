#ifndef PVARS_LAMP_GLOW_EFFECTS_H
#define PVARS_LAMP_GLOW_EFFECTS_H

#include "common.h"

/*
 * Its update: UpdateLampGlowEffects.
 */
typedef struct LampGlowEffectsVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 sound;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ f32 lamp_point_a[4];
    /* 0x40 */ f32 lamp_point_b[4];
    /* 0x50 */ f32 lamp_point_c[4];
    /* 0x60 */ u8 pad_60[0x14];
    /* 0x74 */ s16 timer;
    /* 0x76 */ u8 pad_76[0x2];
    /* 0x78 */ f32 glow_size;
    /* 0x7C */ u8 pad_7C[0x10];
    /* 0x8C */ s32 is_blinking;
    /* 0x90 */ s32 to_camera_90;
    /* 0x94 */ s32 to_camera_94;
} LampGlowEffectsVars;

#endif /* PVARS_LAMP_GLOW_EFFECTS_H */
