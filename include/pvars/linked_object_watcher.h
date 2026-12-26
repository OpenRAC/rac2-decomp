#ifndef PVARS_LINKED_OBJECT_WATCHER_H
#define PVARS_LINKED_OBJECT_WATCHER_H

#include "common.h"

/*
 * Class 1577.
 * Its update: linked_object_watcher_update.
 */
typedef struct LinkedObjectWatcherVars {
    /* 0x00 */ s32 needed_count;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ s32 ids[8];
    /* 0x30 */ s32 classes[8];
} LinkedObjectWatcherVars;

typedef char LinkedObjectWatcherVarsSizeCheck[(sizeof(LinkedObjectWatcherVars) == 0x50) ? 1 : -1];

#endif /* PVARS_LINKED_OBJECT_WATCHER_H */
