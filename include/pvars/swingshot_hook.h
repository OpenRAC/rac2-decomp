#ifndef PVARS_SWINGSHOT_HOOK_H
#define PVARS_SWINGSHOT_HOOK_H

#include "common.h"

/*
 * Class 209 (MOBY_CLASS_SWINGSHOT_HOOK).
 * Its update: swingshot_hook_update.
 */
typedef struct SwingshotHookVars {
    /* 0x00 */ void *swingshot;
    /* 0x04 */ f32 length;
} SwingshotHookVars;

#endif /* PVARS_SWINGSHOT_HOOK_H */
