#ifndef PVARS_BOBBING_SPINNING_OBJECT_H
#define PVARS_BOBBING_SPINNING_OBJECT_H

#include "common.h"

/*
 * Class 2223.
 * Its update: UpdateBobbingSpinningObject.
 */
typedef struct BobbingSpinningObjectVars {
    /* 0x00 */ f32 phase;
    /* 0x04 */ u8 pad_04[0x8C];
} BobbingSpinningObjectVars;

typedef char BobbingSpinningObjectVarsSizeCheck[(sizeof(BobbingSpinningObjectVars) == 0x90) ? 1 : -1];

#endif /* PVARS_BOBBING_SPINNING_OBJECT_H */
