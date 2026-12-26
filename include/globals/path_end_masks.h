#ifndef GLOBALS_PATH_END_MASKS_H
#define GLOBALS_PATH_END_MASKS_H
#include "common.h"

/* One entry of g_path_end_masks: two masks per path slot (was gPathEndMasks). */
typedef struct PathEndMasks {
    /* 0x000 */ u64 first;
    /* 0x008 */ u64 last;
} PathEndMasks;

#endif
