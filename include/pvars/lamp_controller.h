#ifndef PVARS_LAMP_CONTROLLER_H
#define PVARS_LAMP_CONTROLLER_H

#include "common.h"

/*
 * Its update: lamp_controller_update.
 */
typedef struct LampControllerVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0_c;
} LampControllerVars;

#endif /* PVARS_LAMP_CONTROLLER_H */
