#ifndef PVARS_TARGET_MOVER_H
#define PVARS_TARGET_MOVER_H

#include "common.h"

/*
 * Class 2381.
 * Its update: target_mover_update.
 */
typedef struct TargetMoverVars {
    /* 0x00 */ f32 pos[4]; /* 0x00 */
    /* 0x10 */ f32 rot[4]; /* 0x10 */
    /* 0x20 */ s32 point; /* 0x20 */
    /* 0x24 */ f32 time; /* 0x24 */
    /* 0x28 */ f32 t; /* 0x28 */
    /* 0x2C */ s32 trigger; /* 0x2C */
    /* 0x30 */ s32 link; /* 0x30 */
} TargetMoverVars;

#endif /* PVARS_TARGET_MOVER_H */
