#ifndef PVARS_ZONE_EVENT_TRIGGER_H
#define PVARS_ZONE_EVENT_TRIGGER_H

#include "common.h"

/*
 * Class 4475.
 * Its update: zone_event_trigger_update.
 */
typedef struct ZoneEventTriggerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0xC];
} ZoneEventTriggerVars;

typedef char ZoneEventTriggerVarsSizeCheck[(sizeof(ZoneEventTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ZONE_EVENT_TRIGGER_H */
