#ifndef PVARS_ROTATING_TRANSFORM_GROUPS_H
#define PVARS_ROTATING_TRANSFORM_GROUPS_H

#include "common.h"

/*
 * Class 3113.
 * Its update: UpdateRotatingTransformGroups.
 */
typedef struct RotatingTransformGroupsVars {
    /* 0x00 */ s32 groups[3];
    /* 0x0C */ f32 angles[3];
} RotatingTransformGroupsVars;

#endif /* PVARS_ROTATING_TRANSFORM_GROUPS_H */
