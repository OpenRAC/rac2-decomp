#ifndef PVARS_NOTAK_LINKED_TRIGGER_H
#define PVARS_NOTAK_LINKED_TRIGGER_H

#include "common.h"

/*
 * Class 4672.
 * Its update: linked_trigger_update.
 */
typedef struct NotakLinkedTriggerVars {
    /* 0x00 */ s32 camera;
    /* 0x04 */ s32 first_index;
    /* 0x08 */ s32 second_index;
    /* 0x0C */ u8 pad_0C[0x4];
} NotakLinkedTriggerVars;

typedef char NotakLinkedTriggerVarsSizeCheck[(sizeof(NotakLinkedTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_NOTAK_LINKED_TRIGGER_H */
