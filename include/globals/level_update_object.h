#ifndef GLOBALS_LEVEL_UPDATE_OBJECT_H
#define GLOBALS_LEVEL_UPDATE_OBJECT_H
#include "common.h"

/* One entry of g_level_update_object. */
typedef struct LevelUpdateObject {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ void *unk_064;
} LevelUpdateObject;

#endif
