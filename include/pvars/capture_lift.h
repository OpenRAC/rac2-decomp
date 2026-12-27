#ifndef PVARS_CAPTURE_LIFT_H
#define PVARS_CAPTURE_LIFT_H

#include "common.h"

/*
 * Class 3276.
 * Its update: capture_lift_update.
 */
typedef struct CaptureLiftVars {
    /* 0x00 */ u8 *child;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 turn;
    /* 0x0C */ f32 height;
} CaptureLiftVars;

#endif /* PVARS_CAPTURE_LIFT_H */
