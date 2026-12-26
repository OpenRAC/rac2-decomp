#ifndef PVARS_LEVEL_MARKER_H
#define PVARS_LEVEL_MARKER_H

#include "common.h"

/*
 * Classes 4507, 4612.
 * Its update: level_marker_update_fading.
 */
typedef struct LevelMarkerVars {
    /* 0x00 */ s32 group_flag;
    /* 0x04 */ f32 glow;
    /* 0x08 */ s16 turn;
    /* 0x0A */ s16 light;
    /* 0x0C */ f32 size;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 sound;
    /* 0x18 */ u8 pad_18[0x8];
} LevelMarkerVars;

typedef char LevelMarkerVarsSizeCheck[(sizeof(LevelMarkerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LEVEL_MARKER_H */
