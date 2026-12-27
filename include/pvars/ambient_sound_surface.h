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
    /* 0x08 */ f32 texture_part; /* how much of the texture is on the surface */
    /* 0x0C */ s32 delay;
    /* 0x10 */ f32 offset[3]; /* of the surface from the moby, in its own axes */
    /* 0x1C */ f32 forward; /* and this far along its first axis */
    /* 0x20 */ f32 width;
    /* 0x24 */ f32 height;
    /* 0x28 */ s32 noise_textures[2]; /* one of them, at a random place */
    /* 0x30 */ s32 textures[3]; /* one after the other */
    /* 0x3C */ s32 texture_frames; /* how long each one stays */
    /* 0x40 */ s32 sound;
    /* 0x44 */ u8 pad_44[0xC];
} AmbientSoundSurfaceVars;

typedef char AmbientSoundSurfaceVarsSizeCheck[(sizeof(AmbientSoundSurfaceVars) == 0x50) ? 1 : -1];

#endif /* PVARS_AMBIENT_SOUND_SURFACE_H */
