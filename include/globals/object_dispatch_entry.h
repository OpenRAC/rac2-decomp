#ifndef GLOBALS_OBJECT_DISPATCH_ENTRY_H
#define GLOBALS_OBJECT_DISPATCH_ENTRY_H
#include "common.h"

/* One entry of g_camera_types: per-object handler entries. */
typedef struct ObjectDispatchEntry {
    /* 0x000 */ void *entry[5];
} ObjectDispatchEntry;

#endif
