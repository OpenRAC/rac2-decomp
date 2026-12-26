#ifndef PVARS_TRIGGER_LINKED_RECORDS_H
#define PVARS_TRIGGER_LINKED_RECORDS_H

#include "common.h"

/*
 * Class 3551.
 * Its update: trigger_linked_records_update.
 */
typedef struct TriggerLinkedRecordsVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 cuboid_index;
    /* 0x3C */ s32 cuboid;
} TriggerLinkedRecordsVars;

typedef char TriggerLinkedRecordsVarsSizeCheck[(sizeof(TriggerLinkedRecordsVars) == 0x40) ? 1 : -1];

#endif /* PVARS_TRIGGER_LINKED_RECORDS_H */
