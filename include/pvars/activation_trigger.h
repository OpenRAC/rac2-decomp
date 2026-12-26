#ifndef PVARS_ACTIVATION_TRIGGER_H
#define PVARS_ACTIVATION_TRIGGER_H

#include "common.h"

/*
 * Class 3640.
 * Its update: activation_trigger_update.
 */
typedef struct ActivationTriggerVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 scene;
    /* 0x0C */ s32 target_cuboid;
    /* 0x10 */ s32 request;
    /* 0x14 */ s32 request_key;
    /* 0x18 */ s32 works_in_air;
    /* 0x1C */ u8 pad_1C[0x4];
} ActivationTriggerVars;

typedef char ActivationTriggerVarsSizeCheck[(sizeof(ActivationTriggerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_ACTIVATION_TRIGGER_H */
