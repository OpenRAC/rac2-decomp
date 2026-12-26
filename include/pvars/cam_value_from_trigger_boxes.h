#ifndef PVARS_CAM_VALUE_FROM_TRIGGER_BOXES_H
#define PVARS_CAM_VALUE_FROM_TRIGGER_BOXES_H

#include "common.h"

/*
 * Class 3834.
 * Its update: cam_set_value_from_trigger_boxes.
 */
typedef struct CamValueFromTriggerBoxesVars {
    /* 0x00 */ s32 low_cuboid;
    /* 0x04 */ s32 high_cuboid;
    /* 0x08 */ u8 pad_08[0x8];
} CamValueFromTriggerBoxesVars;

typedef char CamValueFromTriggerBoxesVarsSizeCheck[(sizeof(CamValueFromTriggerBoxesVars) == 0x10) ? 1 : -1];

#endif /* PVARS_CAM_VALUE_FROM_TRIGGER_BOXES_H */
