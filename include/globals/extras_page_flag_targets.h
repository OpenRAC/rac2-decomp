#ifndef GLOBALS_EXTRAS_PAGE_FLAG_TARGETS_H
#define GLOBALS_EXTRAS_PAGE_FLAG_TARGETS_H
#include "common.h"

/* One entry of g_extras_page_flag_targets: extras page input. */
typedef struct ExtrasPageFlagTargets {
    /* 0x000 */ u8 pad_000[0x10];
    /* 0x010 */ s32 flags;
} ExtrasPageFlagTargets;

#endif
