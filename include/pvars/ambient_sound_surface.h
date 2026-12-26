#ifndef PVARS_AMBIENT_SOUND_SURFACE_H
#define PVARS_AMBIENT_SOUND_SURFACE_H

#include "common.h"

/*
 * Class 4793.
 * Its update: ambient_sound_surface_update.
 */
typedef struct AmbientSoundSurfaceVars {
    /* 0x00 */ s32 delay_min;
    /* 0x04 */ s32 delay_max;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 delay;
    /* 0x10 */ u8 pad_10[0x18];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 sound;
    /* 0x44 */ u8 pad_44[0xC];
} AmbientSoundSurfaceVars;

typedef char AmbientSoundSurfaceVarsSizeCheck[(sizeof(AmbientSoundSurfaceVars) == 0x50) ? 1 : -1];

#endif /* PVARS_AMBIENT_SOUND_SURFACE_H */
