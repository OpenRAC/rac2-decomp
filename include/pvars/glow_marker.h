#ifndef PVARS_GLOW_MARKER_H
#define PVARS_GLOW_MARKER_H

#include "common.h"

/*
 * Class 4411.
 * Its update: glow_marker_update.
 */
typedef struct GlowMarkerVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ s32 child;
    /* 0x08 */ f32 glow_phase;
    /* 0x0C */ s32 is_started;
    /* 0x10 */ s32 group_flag;
    /* 0x14 */ s32 sound;
    /* 0x18 */ u8 pad_18[0x8];
} GlowMarkerVars;

typedef char GlowMarkerVarsSizeCheck[(sizeof(GlowMarkerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_GLOW_MARKER_H */
