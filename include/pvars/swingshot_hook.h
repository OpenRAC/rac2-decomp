#ifndef PVARS_SWINGSHOT_HOOK_H
#define PVARS_SWINGSHOT_HOOK_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 209 (MOBY_CLASS_SWINGSHOT_HOOK).
 * Its update: swingshot_hook_update.
 */
typedef struct SwingshotHookVars {
    /* 0x00 */ Moby *swingshot;
    /* 0x04 */ f32 speed; /* how far it flies in one frame */
} SwingshotHookVars;

#endif /* PVARS_SWINGSHOT_HOOK_H */
