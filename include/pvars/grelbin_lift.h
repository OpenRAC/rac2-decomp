#ifndef PVARS_GRELBIN_LIFT_H
#define PVARS_GRELBIN_LIFT_H

#include "common.h"

/*
 * Class 4429 (MOBY_CLASS_GRELBIN_LIFT).
 * Its update: grelbin_lift_update.
 */
typedef struct GrelbinLiftVars {
    /* 0x00 */ u8 *other;
    /* 0x04 */ f32 angle;
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 time;
} GrelbinLiftVars;

#endif /* PVARS_GRELBIN_LIFT_H */
