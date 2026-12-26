#ifndef PVARS_COLLECTIBLE_MARKER_H
#define PVARS_COLLECTIBLE_MARKER_H

#include "common.h"

/*
 * Class 3232.
 * Its update: collectible_marker_update.
 */
typedef struct CollectibleMarkerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 glow_phase;
    /* 0x08 */ s32 is_started;
    /* 0x0C */ u8 pad_0C[0x4];
} CollectibleMarkerVars;

typedef char CollectibleMarkerVarsSizeCheck[(sizeof(CollectibleMarkerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_COLLECTIBLE_MARKER_H */
