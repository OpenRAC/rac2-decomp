#ifndef PVARS_BEAM_TO_TARGET_H
#define PVARS_BEAM_TO_TARGET_H

#include "common.h"

/*
 * Class 4360.
 * Its update: beam_to_target_update.
 */
typedef struct BeamToTargetVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} BeamToTargetVars;

typedef char BeamToTargetVarsSizeCheck[(sizeof(BeamToTargetVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BEAM_TO_TARGET_H */
