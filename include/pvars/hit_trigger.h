#ifndef PVARS_HIT_TRIGGER_H
#define PVARS_HIT_TRIGGER_H

#include "common.h"

/*
 * Class 4871.
 * Its update: hit_trigger_update.
 */
typedef struct HitTriggerVars {
    /* 0x00 */ s32 stays_on;
    /* 0x04 */ u8 pad_04[0xC];
} HitTriggerVars;

typedef char HitTriggerVarsSizeCheck[(sizeof(HitTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_HIT_TRIGGER_H */
