#ifndef GLOBALS_RECORDED_MOBY_CLASSES_H
#define GLOBALS_RECORDED_MOBY_CLASSES_H
#include "common.h"

/* The record of g_recorded_moby_classes. */
typedef struct RecordedMobyClasses {
    /* 0x000 */ s32 entries[64];
    /* 0x100 */ s32 count;
} RecordedMobyClasses;

#endif
