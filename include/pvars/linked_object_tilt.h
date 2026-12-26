#ifndef PVARS_LINKED_OBJECT_TILT_H
#define PVARS_LINKED_OBJECT_TILT_H

#include "common.h"

/*
 * Class 2317 (MOBY_CLASS_SEESAW_BEAM).
 * Its update: UpdateLinkedObjectTilt.
 */
typedef struct LinkedObjectTiltVars {
    /* 0x00 */ void *beam_end_00;
    /* 0x04 */ void *beam_end_04;
    /* 0x08 */ f32 previous_tilt;
    /* 0x0C */ s32 moby_index;
    /* 0x10 */ s32 linked_on;
    /* 0x14 */ s32 first_end;
    /* 0x18 */ s32 second_end;
    /* 0x1C */ u8 pad_1C[0x4];
} LinkedObjectTiltVars;

typedef char LinkedObjectTiltVarsSizeCheck[(sizeof(LinkedObjectTiltVars) == 0x20) ? 1 : -1];

#endif /* PVARS_LINKED_OBJECT_TILT_H */
