#ifndef PVARS_CARRIED_MARKER_H
#define PVARS_CARRIED_MARKER_H

#include "common.h"

/*
 * Class 4696.
 * Its update: carried_marker_update.
 */
typedef struct CarriedMarkerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0xC];
} CarriedMarkerVars;

typedef char CarriedMarkerVarsSizeCheck[(sizeof(CarriedMarkerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_CARRIED_MARKER_H */
