#ifndef PVARS_HOVER_VEHICLE_MOBY_H
#define PVARS_HOVER_VEHICLE_MOBY_H

#include "common.h"
#include "structs/vector.h"

/*
 * Class 2131 (MOBY_CLASS_HOVER_VEHICLE).
 * Its update: UpdateHoverVehicleMoby.
 */
typedef struct HoverVehicleMobyVars {
    /* 0x00 */ Vec4 velocity;
    /* 0x10 */ Vec4 other;
    /* 0x20 */ f32 lean;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ f32 heading;
    /* 0x2C */ u8 pad_2C[0xC];
    /* 0x38 */ f32 phase;
    /* 0x3C */ f32 bob;
    /* 0x40 */ f32 tilt_x;
    /* 0x44 */ f32 tilt_y;
    /* 0x48 */ f32 base_height;
    /* 0x4C */ f32 throttle;
    /* 0x50 */ f32 health;
} HoverVehicleMobyVars;

#endif /* PVARS_HOVER_VEHICLE_MOBY_H */
