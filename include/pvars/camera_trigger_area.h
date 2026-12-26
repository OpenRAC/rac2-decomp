#ifndef PVARS_CAMERA_TRIGGER_AREA_H
#define PVARS_CAMERA_TRIGGER_AREA_H

#include "common.h"

/*
 * Class 2571.
 * Its update: camera_trigger_area_update.
 */
typedef struct CameraTriggerAreaVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x88];
} CameraTriggerAreaVars;

typedef char CameraTriggerAreaVarsSizeCheck[(sizeof(CameraTriggerAreaVars) == 0x90) ? 1 : -1];

#endif /* PVARS_CAMERA_TRIGGER_AREA_H */
