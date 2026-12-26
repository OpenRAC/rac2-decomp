#ifndef PVARS_MEGACORP_VENDOR_H
#define PVARS_MEGACORP_VENDOR_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 1143 (MOBY_CLASS_MEGACORP_VENDOR_LOGO).
 * Its update: megacorp_vendor_logo_update.
 */
typedef struct MegacorpVendorVars {
    /* 0x00 */ Manipulator joint;
    /* 0x40 */ f32 angle;
} MegacorpVendorVars;

#endif /* PVARS_MEGACORP_VENDOR_H */
