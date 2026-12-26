#ifndef PVARS_SPATIAL_TRIGGER_H
#define PVARS_SPATIAL_TRIGGER_H

#include "common.h"

/* From rac1-decomp (include/pvars/spatial_trigger.h, GPL-3.0): only what the code here uses. */

/* Variables of a spatial trigger (class 258), all from the level. The hero or the camera is inside when it is in one of
   its places: near the trigger, in the outline of a path, or in a volume. */
typedef struct SpatialTriggerVars {
    s32 path; /* 0x00 number of a path that goes round the place, -1 none */
    f32 radius; /* 0x04 round the trigger itself, 0 or below none */
    s32 volumes[6]; /* 0x08 numbers of cuboids, -1 none */
    s32 groups[12]; /* 0x20 groups of mobys that it switches, -1 none */
    s32 mobys[11]; /* 0x50 single mobys that it switches, -1 none */
    /* What it switches: 1 is on inside and off outside, -1 the other way round, 0 leaves it. */
    s8 updates; /* 0x7C they run */
    s8 shows; /* 0x7D they are drawn */
    s8 by_camera; /* 0x7E not 0: tests the camera, not the hero */
    s8 collides; /* 0x7F */
} SpatialTriggerVars;

#endif /* PVARS_SPATIAL_TRIGGER_H */
