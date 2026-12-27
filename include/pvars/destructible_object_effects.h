#ifndef PVARS_DESTRUCTIBLE_OBJECT_EFFECTS_H
#define PVARS_DESTRUCTIBLE_OBJECT_EFFECTS_H

#include "common.h"

/*
 * Class 3902 (MOBY_CLASS_DESTRUCTIBLE_OBJECT_EFFECTS).
 * Its update: UpdateDestructibleObjectEffects.
 */
typedef struct DestructibleObjectEffectsVars {
    /* 0x00 */ s32 enabled;
    /* 0x04 */ void *handle;
    /* 0x08 */ s32 timer;
} DestructibleObjectEffectsVars;

#endif /* PVARS_DESTRUCTIBLE_OBJECT_EFFECTS_H */
