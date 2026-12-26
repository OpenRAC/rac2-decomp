#ifndef PVARS_ENDAKO_OBJECT_GROUP_H
#define PVARS_ENDAKO_OBJECT_GROUP_H

#include "common.h"

/*
 * Class 4583.
 * Its update: object_group_pulse_colors.
 */
typedef struct EndakoObjectGroupVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 phase_speed;
    /* 0x08 */ f32 phase_step;
    /* 0x0C */ u8 pad_0C[0x24];
} EndakoObjectGroupVars;

typedef char EndakoObjectGroupVarsSizeCheck[(sizeof(EndakoObjectGroupVars) == 0x30) ? 1 : -1];

#endif /* PVARS_ENDAKO_OBJECT_GROUP_H */
