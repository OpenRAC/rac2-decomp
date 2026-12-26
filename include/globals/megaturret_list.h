#ifndef GLOBALS_MEGATURRET_LIST_H
#define GLOBALS_MEGATURRET_LIST_H
#include "common.h"

/* The record of g_megaturret_list. */
typedef struct MegaturretList {
    /* 0x000 */ s32 owners[64];
    /* 0x100 */ s32 active[64];
    /* 0x200 */ s32 extra[8];
    /* 0x220 */ s32 count;
    /* 0x224 */ s32 flag;
    /* 0x228 */ s32 limit;
} MegaturretList;

#endif
