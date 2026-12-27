#ifndef PVARS_WATER_SURFACE_H
#define PVARS_WATER_SURFACE_H

#include "common.h"

struct Moby;

/*
 * A water surface with two copies of its model.
 * Its function: water_register_model_header.
 */
typedef struct WaterSurfaceVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 frame; /* the copy that is drawn */
    /* 0x15 */ u8 pad_15[0x7];
    /* 0x1C */ s32 slot;
} WaterSurfaceVars;

#endif /* PVARS_WATER_SURFACE_H */
