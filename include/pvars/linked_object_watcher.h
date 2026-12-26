#ifndef PVARS_LINKED_OBJECT_WATCHER_H
#define PVARS_LINKED_OBJECT_WATCHER_H

#include "common.h"

/*
 * Class 1577.
 * Its update: linked_object_watcher_update.
 */
typedef struct LinkedObjectWatcherVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4C];
} LinkedObjectWatcherVars;

typedef char LinkedObjectWatcherVarsSizeCheck[(sizeof(LinkedObjectWatcherVars) == 0x50) ? 1 : -1];

#endif /* PVARS_LINKED_OBJECT_WATCHER_H */
